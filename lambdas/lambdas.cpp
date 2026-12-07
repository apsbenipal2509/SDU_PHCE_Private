#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <string_view>

#include "click_handler.h"
#include "hardware/i2c.h"
#include "i2c_bus.h"
#include "led.h"
#include "pico/stdlib.h"
#include "rgb_led.h"
#include "ssd1306.h"

constexpr std::uint32_t LED_PIN {7};
constexpr std::uint32_t BUTTON_PIN {10};
constexpr std::uint32_t SDA_PIN {4};
constexpr std::uint32_t SCL_PIN {5};
constexpr std::uint32_t I2C_BAUDRATE {100'000};  // 100 kHz
constexpr std::uint32_t POLL_MS {10};
constexpr std::uint8_t DIM {40};  // the colored LED is very bright
constexpr std::size_t CALLBACK_COUNT {7};

// Where the text goes on the OLED
constexpr std::uint32_t TEXT_COLUMN {0};
constexpr std::uint32_t TEXT_PAGE {3};

// Numbers for show_lambda_types()
constexpr int SMALL {2};
constexpr int BIG {3};
constexpr int BEFORE {10};
constexpr int AFTER {99};
constexpr int ADD {5};
constexpr double FRACTION {3.5};

// A plain function, for the function pointer part of the showcase.
void say_hello()
{
    std::cout << "plain function: hello" << std::endl;
}

// ---------------------------------------------------------------------------
// Part 1: the different kinds of lambda.
//
// Syntax:  [captures](parameters) mutable -> return_type { body }
//           ^ what the lambda may use from the code around it
// ---------------------------------------------------------------------------
void show_lambda_types()
{
    std::cout << "=== Lambda types ===" << std::endl;

    // 1. No captures: [] sees nothing from outside.
    auto no_capture {[]() { std::cout << "1. no captures" << std::endl; }};
    no_capture();

    // 2. Parameters and a return value. "-> int" is optional: the compiler can work
    //    it out.
    auto add {[](int a, int b) -> int { return a + b; }};
    std::cout << "2. add(2, 3) = " << add(SMALL, BIG) << std::endl;

    // 3. Capture by reference: [&x]. The lambda uses the ORIGINAL variable.
    auto by_ref_count {0};
    auto by_ref {[&by_ref_count]() { ++by_ref_count; }};
    by_ref();
    by_ref();
    std::cout << "3. by reference: original is now " << by_ref_count << std::endl;

    // 4. Capture by value: [x]. The lambda gets its own COPY, made when the lambda is
    //    made.
    int value {BEFORE};
    auto by_value {[value]() { std::cout << "4. by value: " << value << std::endl; }};
    value = AFTER;
    by_value();

    // 5. mutable: a by-value copy is const by default. mutable lets the lambda
    //    change ITS OWN copy.
    auto original {0};
    auto mutable_lambda {[original]() mutable { return ++original; }};
    mutable_lambda();
    std::cout << "5. mutable: copy = " << mutable_lambda() << ", original = " << original
              << std::endl;

    // 6. Init capture: make a NEW variable in the capture list.
    //    A lambda with its own state, without a variable outside.
    auto counter {[n = 0]() mutable { return ++n; }};
    counter();
    counter();
    std::cout << "6. init capture: third call = " << counter() << std::endl;

    // 7. Generic lambda: auto parameters. The lambda works for many types.
    auto show {[](auto x) { std::cout << "7. generic: " << x << std::endl; }};
    show(BEFORE);
    show(FRACTION);
    show("text");

    // 8. A lambda that returns a lambda (a factory). The inner one copies n.
    auto make_adder {[](int n) { return [n](int x) { return x + n; }; }};
    auto add_five {make_adder(ADD)};
    std::cout << "8. factory: add_five(10) = " << add_five(BEFORE) << std::endl;

    // -----------------------------------------------------------------------
    // Part 2: ways to store a lambda.
    // -----------------------------------------------------------------------

    // a) auto: every lambda has its own type without a name. No overhead.
    //    But two lambdas can never share a variable or an array.
    auto stored_auto {[]() { std::cout << "a) auto" << std::endl; }};
    stored_auto();

    // b) Function pointer: ONLY for lambdas without captures. They convert by
    //    themselves.
    void (*stored_pointer)() {[]() { std::cout << "b) function pointer" << std::endl; }};
    stored_pointer();

    //    A plain function fits the same pointer type:
    stored_pointer = say_hello;
    stored_pointer();

    //    This does NOT compile. A lambda with captures holds data, and a function
    //    pointer has no room for it:
    //        void (*bad)() {[value]() { std::cout << value; }};

    // c) std::function: holds ANY callable with the same parameters and return type,
    //    captures too. It can get a new value and go in an array. It costs a little: it
    //    may take memory from the heap.
    std::function<void()> stored_function {
        [value]() { std::cout << "c) std::function, captured = " << value << std::endl; }};
    stored_function();
    stored_function = []() { std::cout << "c) same std::function, another lambda" << std::endl; };
    stored_function();
    stored_function = say_hello;  // a function pointer fits as well
    stored_function();

    std::cout << "=== end ===" << std::endl << std::endl;
}

// One entry in the list that the button steps through.
struct NamedCallback
{
    std::string_view name;
    std::function<void()> action;
};

int main()
{
    stdio_init_all();

    std::cout << "lambdas started" << std::endl;
    show_lambda_types();

    // The hardware
    hw::Led led {LED_PIN};
    hw::RgbLed rgb;
    hw::I2cBus bus {i2c0, SDA_PIN, SCL_PIN, I2C_BAUDRATE};
    if (!bus.is_free())
    {
        std::cout << "I2C bus is stuck. Take the power off the Pico and the PicoBricks, "
                  << "then put it back." << std::endl;
    }
    hw::Ssd1306 display {bus};
    hw::ClickHandler button {BUTTON_PIN};

    // -----------------------------------------------------------------------
    // The callbacks. All lambdas.
    //
    // They capture the hardware BY REFERENCE ([&led]): we want to switch the real LED,
    // not a copy of it. The objects live in main(), which never returns, so the
    // references stay valid.
    // -----------------------------------------------------------------------

    // 1. Turn the LED on.
    auto led_on {[&led]() { led.set(true); }};

    // 2. Turn the colored LED on with a color.
    //    A factory: give it a color, get a callback back. The returned lambda keeps
    //    rgb by reference and the three color values by copy.
    auto make_color_callback {[&rgb](std::uint8_t red, std::uint8_t green, std::uint8_t blue)
                              {
                                  return [&rgb, red, green, blue]()
                                  { rgb.set_color(red, green, blue); };
                              }};
    auto color_red {make_color_callback(DIM, 0, 0)};
    auto color_green {make_color_callback(0, DIM, 0)};
    auto color_blue {make_color_callback(0, 0, DIM)};

    // 3. Write something on the OLED.
    // TODO 1: write a lambda oled_text. It clears the OLED, writes a text on it and
    //         shows it.
    auto oled_text {[&display]()
    {
        display.clear();
        display.draw_text(TEXT_COLUMN, TEXT_PAGE, "Hello from Pico!");
        display.show();
    }};

    // 4. Print something in the console. No captures: this one could be a plain
    //    function pointer too.
    auto console_print {[]() { std::cout << "Button pressed!" << std::endl; }};

    // 5. A combination. It copies the other lambdas into itself ([led_on, ...] is by
    //    value) and calls them. That is fine: each of them only holds a reference.
    // TODO 2: add oled_text to combined, so it runs all four actions.
    auto combined {[led_on, color_green, console_print, oled_text]()
                   {
                       led_on();
                       color_green();
                       console_print();
                       oled_text();
                   }};

    // 6. Everything off.
    // TODO 3: write a lambda all_off. It puts back what the other callbacks changed:
    //         the LED, the colored LED and the OLED.
    auto all_off {[&led, &rgb, &display]()
    {
        led.set(false);
        rgb.off();
        display.clear();
        display.show();
    }};

    // Many lambdas in one list. An array holds ONE type and every lambda has its own,
    // so std::function<void()> is the common type. A function pointer would not work
    // here: most of these lambdas have captures.
    // TODO 4: add oled_text and all_off to the list. Make CALLBACK_COUNT fit.
    const std::array<NamedCallback, CALLBACK_COUNT> callbacks {{
        {"LED on", led_on},
        {"Colored LED: red", color_red},
        {"Colored LED: blue", color_blue},
        {"Console print", console_print},
        {"OLED text", oled_text},
        {"Combined", combined},
        {"All off", all_off},
    }};

    // The button callback: runs the next one in the list on every click.
    // - callbacks is captured by reference: no copy of the whole list.
    // - index is an init capture: the lambda's own counter. It changes, so: mutable.
    button.set_callback([&callbacks, index = std::size_t {0}]() mutable
                        {
                            std::cout << "Running: " << callbacks[index].name << std::endl;
                            callbacks[index].action();
                            index = (index + 1) % callbacks.size();
                        });

    // Another callback is one line. For example, one fixed lambda:
    //     button.set_callback([&led]() { led.set(false); });
    // Or a plain function (it converts to std::function by itself):
    //     button.set_callback(say_hello);

    // TODO 5: write your own lambda and set it as the callback, in place of the one
    //         above. It must capture at least one variable.
    button.set_callback([&led]()
    {
        led.set(!led.is_on());
    });

    std::cout << "Press the button." << std::endl;

    while (true)
    {
        button.poll();
        sleep_ms(POLL_MS);
    }
}
