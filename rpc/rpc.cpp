#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string_view>

#include "core_rpc.h"
#include "pico/multicore.h"
#include "pico/stdlib.h"

constexpr std::uint32_t LED_PIN {7};
constexpr std::uint32_t SLOW_MS {1000};   // how long slow_double() works
constexpr std::uint32_t BLINK_MS {50};
constexpr std::uint32_t ROUND_MS {2000};  // the pause between two rounds
constexpr std::uint32_t CLAMP_LIMIT {5};

// The numbers of the functions that Core 1 can run
constexpr std::uint32_t WHICH_CORE {0};
constexpr std::uint32_t SLOW_DOUBLE {1};
constexpr std::uint32_t CLAMP {2};
constexpr std::uint32_t TOTAL {3};

// A callback: a plain function, given to rpc::add() as a pointer.
// It does not use its argument, so the parameter has no name.
std::uint32_t which_core(std::uint32_t)
{
    return get_core_num();
}

// A slow callback: it waits SLOW_MS, then returns two times its argument.
std::uint32_t slow_double(std::uint32_t value)
{
    sleep_ms(SLOW_MS);
    return value + value;
}

// A function object: an object that is called like a function.
// It keeps the sum of all the values it got.
class Total
{
public:
    // TODO 2: write operator(). It adds its argument to total_ and returns total_.
    std::uint32_t operator()(std::uint32_t value)
    {
        total_ += value;
        return total_;
    }

private:
    std::uint32_t total_ {0};
};

void print_result(std::string_view name, std::uint32_t argument, std::uint32_t result)
{
    std::cout << name << "(" << argument << ") = ";
    if (result == rpc::NO_FUNCTION)
    {
        std::cout << "no function" << std::endl;
    }
    else
    {
        std::cout << result << std::endl;
    }
}

int main()
{
    stdio_init_all();

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    std::cout << "main() runs on core " << get_core_num() << std::endl;

    std::uint32_t limit {CLAMP_LIMIT};

    rpc::add(WHICH_CORE, which_core);

    rpc::add(SLOW_DOUBLE, slow_double);

    // TODO 1: add a lambda as CLAMP. It captures limit and returns its argument, but
    rpc::add(CLAMP, [limit](std::uint32_t value)
    {
        return std::min(value, limit);
    });
    //         never more than limit.

    // TODO 2: add a Total object as TOTAL.
    rpc::add(TOTAL, Total {});
    
    rpc::start();

    auto count {1u};
    while (true)
    {
        std::cout << std::endl;
        print_result("which_core", 0, rpc::call(WHICH_CORE, 0));
        print_result("clamp", count, rpc::call(CLAMP, count));
        print_result("total", count, rpc::call(TOTAL, count));

        // Blocking: Core 0 waits inside call() until Core 1 is done
        print_result("slow_double", count, rpc::call(SLOW_DOUBLE, count));

        // TODO 3: ask for SLOW_DOUBLE again, without blocking. Until the result is
        //         there, toggle the LED every BLINK_MS and count the toggles. Then print
        rpc::send(SLOW_DOUBLE, count);

std::uint32_t toggles {0};
bool led_state {false};

while (!rpc::ready())
{
    led_state = !led_state;
    gpio_put(LED_PIN, led_state);
    ++toggles;
    sleep_ms(BLINK_MS);
}

gpio_put(LED_PIN, false);

print_result("slow_double", count, rpc::receive());
std::cout << "LED toggles while waiting: " << toggles << std::endl;
        //         the result and the count.

        ++count;
        sleep_ms(ROUND_MS);
    }
}
