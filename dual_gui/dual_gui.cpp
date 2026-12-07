#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>

#include "hardware/adc.h"
#include "hardware/i2c.h"
#include "i2c_bus.h"
#include "pico/multicore.h"
#include "pico/stdlib.h"
#include "progress_bar.h"
#include "screen.h"
#include "shtc3.h"
#include "ssd1306.h"
#include "text.h"
#include "widget.h"

constexpr std::uint32_t SDA_PIN {4};
constexpr std::uint32_t SCL_PIN {5};
constexpr std::uint32_t I2C_BAUDRATE {100'000};  // 100 kHz
constexpr std::uint32_t POT_PIN {26};
constexpr std::uint32_t POT_ADC_INPUT {0};  // GP26 is ADC input 0
constexpr std::uint32_t FULL_RAW {4000};    // The knob at its end. 12 bits go to 4095
constexpr auto POT_SAMPLES {64};
constexpr std::uint32_t POT_SAMPLE_GAP_US {100};
constexpr std::uint32_t POT_DEAD_BAND {10};  // Smaller changes than this are noise
constexpr std::uint32_t UPDATE_MS {100};

// After a flash, the Debug Probe stops Core 1 once more, a moment after the program
// starts. Core 1 must start after that, or it is lost.
constexpr std::uint32_t PROBE_MS {500};

// The knob picks the time between two measurements: 200 ms to 2200 ms
constexpr std::uint32_t MIN_PERIOD_MS {200};
constexpr std::uint32_t PERIOD_STEP_MS {20};  // per percent of the knob

// Where the widgets go, in pixels
constexpr std::uint32_t LEFT {8};
constexpr std::uint32_t TITLE_Y {0};
constexpr std::uint32_t TEMPERATURE_Y {16};
constexpr std::uint32_t BAR_Y {32};
constexpr std::uint32_t BAR_WIDTH {112};
constexpr std::uint32_t BAR_HEIGHT {16};
constexpr std::uint32_t PERIOD_Y {56};
constexpr std::size_t WIDGET_COUNT {4};

// A measurement is one FIFO slot: the temperature in the top 16 bits, the humidity in
// the low 16 bits. Both in tenths: 21.5 C is 215.
constexpr std::uint32_t HALF_BITS {16};
constexpr std::uint32_t HALF_MASK {0xFFFF};
constexpr std::uint32_t TENTHS {10};

constexpr std::uint32_t pack(std::uint32_t temperature, std::uint32_t humidity)
{
    return (temperature << HALF_BITS) | (humidity & HALF_MASK);
}

constexpr std::uint32_t temperature_of(std::uint32_t measurement)
{
    return measurement >> HALF_BITS;
}

constexpr std::uint32_t humidity_of(std::uint32_t measurement)
{
    return measurement & HALF_MASK;
}

// A float as tenths. shortcut: below zero it gives 0. Use a signed type if the Pico
// goes outside in winter.
std::uint32_t to_tenths(float value)
{
    return static_cast<std::uint32_t>(std::max(value, 0.0f) * static_cast<float>(TENTHS));
}

// Turns 215 into "21.5".
std::string tenths_text(std::uint32_t tenths)
{
    return std::to_string(tenths / TENTHS) + "." + std::to_string(tenths % TENTHS);
}

// The one I2C bus. The OLED on Core 0 and the SHTC3 on Core 1 share it.
// It is made at the first call: main() calls it before Core 1 starts.
hw::I2cBus& shared_bus()
{
    static hw::I2cBus bus {i2c0, SDA_PIN, SCL_PIN, I2C_BAUDRATE};
    return bus;
}

// Core 1: measurement. It never touches the screen or the knob.
void measure_on_core1()
{
    hw::Shtc3 sensor {shared_bus()};
    std::uint32_t period_ms {MIN_PERIOD_MS};

    while (true)
    {
        // A command from Core 0 is a new period, in ms. The last one counts.
        while (multicore_fifo_rvalid())
        {
            period_ms = multicore_fifo_pop_blocking();
        }

        if (sensor.measure())
        {
            // TODO 2: send the measurement to Core 0, as one value. If the FIFO is
            const std::uint32_t measurement {
                pack(to_tenths(sensor.temperature()), to_tenths(sensor.humidity()))
            };
            if (multicore_fifo_wready())
            {
                multicore_fifo_push_blocking(measurement);
            }
            //         full, skip it: Core 1 must not wait for Core 0.
        }

        sleep_ms(period_ms);
    }
}

// How far the pot is turned, 0 to 100 %.
std::uint32_t read_pot_percent()
{
    adc_select_input(POT_ADC_INPUT);

    // One reading jumps up and down by about 100. The noise comes in waves, so the
    // readings are spread over a few milliseconds. Their average is steady.
    std::uint32_t sum {0};
    for (auto sample {0}; sample < POT_SAMPLES; ++sample)
    {
        sum += adc_read();
        sleep_us(POT_SAMPLE_GAP_US);
    }
    const std::uint32_t average {sum / POT_SAMPLES};

    // The value in use only follows a change larger than the dead band. So the percent
    // does not flip when the knob sits between two numbers.
    static std::uint32_t raw {0};  // Static: it keeps its value between calls
    const std::uint32_t change {average > raw ? average - raw : raw - average};
    if (change > POT_DEAD_BAND)
    {
        raw = average;
    }

    // Everything from FULL_RAW up is 100 %
    return std::min(raw * gui::ProgressBar::MAX_PERCENT / FULL_RAW,
                    gui::ProgressBar::MAX_PERCENT);
}

// Core 0: the user interface. Knob and OLED.
int main()
{
    stdio_init_all();

    std::cout << "Dual GUI started. Turn the knob." << std::endl;

    adc_init();
    adc_gpio_init(POT_PIN);

    hw::I2cBus& bus {shared_bus()};
    if (!bus.is_free())
    {
        std::cout << "I2C bus is stuck. Take the power off the Pico and the PicoBricks, "
                  << "then put it back." << std::endl;
    }
    hw::Ssd1306 display {bus};
    gui::Screen screen {display};

    const gui::Label title {LEFT, TITLE_Y, "Climate"};
    gui::Label temperature {LEFT, TEMPERATURE_Y, "waiting"};
    gui::ProgressBar humidity {LEFT, BAR_Y, BAR_WIDTH, BAR_HEIGHT};
    gui::Label period {LEFT, PERIOD_Y, ""};

    const std::array<const gui::Widget*, WIDGET_COUNT> widgets {&title, &temperature,
                                                                &humidity, &period};

    sleep_ms(PROBE_MS);

    // TODO 1: start measure_on_core1() on Core 1.
    multicore_launch_core1(measure_on_core1);

    std::uint32_t period_ms {0};
    while (true)
    {
        // The knob changed: send the new period to Core 1 as a command
        const std::uint32_t new_period_ms {MIN_PERIOD_MS +
                                           (read_pot_percent() * PERIOD_STEP_MS)};
        if (new_period_ms != period_ms && multicore_fifo_wready())
        {
            period_ms = new_period_ms;
            multicore_fifo_push_blocking(period_ms);
            period.set_text("every " + std::to_string(period_ms) + " ms");
        }

        // TODO 3: if a measurement waits in the FIFO, take it. Show the temperature in
        if (multicore_fifo_rvalid())
        {
            const std::uint32_t measurement {multicore_fifo_pop_blocking()};

            temperature.set_text(
                tenths_text(temperature_of(measurement)) + " C"
            );

            humidity.set_percent(humidity_of(measurement) / TENTHS);
        }
        //         the label, as "21.5 C". Give the humidity to the bar, in whole percent.

        screen.clear();
        for (const gui::Widget* widget : widgets)
        {
            screen.draw(*widget);
        }
        screen.show();

        sleep_ms(UPDATE_MS);
    }
}
