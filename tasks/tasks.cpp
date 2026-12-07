#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>

#include "hardware/i2c.h"
#include "i2c_bus.h"
#include "pico/stdlib.h"
#include "shtc3.h"

constexpr std::uint32_t SDA_PIN {4};
constexpr std::uint32_t SCL_PIN {5};
constexpr std::uint32_t I2C_BAUDRATE {100'000};  // 100 kHz
constexpr std::uint32_t LED_PIN {7};

constexpr std::uint32_t STEP_MS {500};   // the time between two rounds
constexpr std::uint32_t SLOW_MS {2000};  // for step 8
constexpr float HUMIDITY_LIMIT {70.0f};  // percent
constexpr std::size_t TASK_COUNT {4};

// Everything the tasks share. Each task gets it as a reference.
struct Climate
{
    hw::Shtc3& sensor;
    bool valid {false};        // false if the last measurement failed
    float temperature {0.0f};  // degrees Celsius
    float humidity {0.0f};     // percent
    bool too_wet {false};
};

// Task: reads the sensor.
void measure(Climate& climate)
{
    climate.valid = climate.sensor.measure();
    if (climate.valid)
    {
        climate.temperature = climate.sensor.temperature();
        climate.humidity = climate.sensor.humidity();
    }
}

// Task: decides if the air is too wet.
void check(Climate& climate)
{
    climate.too_wet = climate.valid && climate.humidity > HUMIDITY_LIMIT;
}

// Task: prints one line.
void report(Climate& climate)
{
    sleep_ms(SLOW_MS);
    if (!climate.valid)
    {
        std::printf("measure failed\n");
        return;
    }
    std::printf("%.1f C, %.1f %%", climate.temperature, climate.humidity);
    if (climate.too_wet)
    {
        std::printf(", too wet");
    }
    std::printf("\n");
}

// Task: toggles the LED. It does not use the Climate, so the parameter has no name.
void heartbeat(Climate&)
{
    gpio_put(LED_PIN, !gpio_get(LED_PIN));
}

// TODO 1: give the type "pointer to a function like measure()" the name Task.
using Task = void (*)(Climate&);

// TODO 2: write execute(). It takes the array of tasks and the Climate. It runs every
void execute(const std::array<Task, TASK_COUNT>& tasks, Climate& climate)
{
    while (true)
    {
        for (Task task : tasks)
        {
            task(climate);
        }
        sleep_ms(STEP_MS);
    }
}
//         task in order, waits STEP_MS, and starts again. It never returns.

int main()
{
    stdio_init_all();

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    hw::I2cBus bus {i2c0, SDA_PIN, SCL_PIN, I2C_BAUDRATE};
    hw::Shtc3 sensor {bus};
    Climate climate {sensor};

    // TODO 3: put the tasks in an array and give it to execute(). Remove the loop.
    const std::array<Task, TASK_COUNT> tasks {measure, check, report, heartbeat};
    execute(tasks, climate);
    while (true)
    {
        measure(climate);
        check(climate);
        report(climate);
        sleep_ms(STEP_MS);
    }
}
