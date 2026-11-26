#include <cstdint>

#include "pico/stdlib.h"

constexpr std::uint32_t LED_PIN {7};
constexpr std::uint32_t BLINK_MS {500};

// A function object that switches one LED.
class LedSwitch
{
public:
    // TODO 1: write the constructor. It takes the pin, keeps it and makes it an output.

    // TODO 2: write operator(). It takes a bool and switches the LED on or off.

private:
    std::uint32_t pin_;
};

int main()
{
    stdio_init_all();

    // TODO 3: make a LedSwitch for LED_PIN. Call it like a function to blink the LED:
    //         BLINK_MS on, BLINK_MS off.

    while (true)
    {
        sleep_ms(BLINK_MS);
    }
}
