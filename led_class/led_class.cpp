#include <cstdint>
#include <iostream>

#include "pico/stdlib.h"

constexpr std::uint32_t LED_PIN {7};
constexpr std::uint32_t BLINK_MS {1000};

// TODO 1: define the class Led from the class diagram in homework.md.
class Led
{
public:
    explicit Led(std::uint32_t pin) : pin_{pin}, state_{false}
    {
        gpio_init(pin_);
        gpio_set_dir(pin_, GPIO_OUT);
        gpio_put(pin_, state_);
    }

    void toggle()
    {
        state_ = !state_;
        gpio_put(pin_, state_);
    }

    bool is_on() const
    {
        return state_;
    }

private:
    std::uint32_t pin_;
    bool state_;
};

int main()
{
    stdio_init_all();

    // TODO 2: create an Led object named led on LED_PIN.
    Led led {LED_PIN};

    while (true)
    {
        // TODO 3: toggle the LED. Print "LED is on" or "LED is off", using is_on().
        led.toggle();

    if (led.is_on())
    {
        std::cout << "LED is on" << std::endl;
    }
    else
    {
        std::cout << "LED is off" << std::endl;
    }
        sleep_ms(BLINK_MS);
    }
}
