#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <string_view>

#include "pico/stdlib.h"

constexpr std::uint32_t LED_PIN {7};
constexpr std::uint32_t CYCLE_MS {2000};
constexpr auto ON_EVERY {2U};  // the command is LED_ON in every second cycle

constexpr std::size_t COMMAND_BYTES {16};
constexpr std::size_t ALERT_BYTES {16};   // room for 15 characters and the '\0'
constexpr std::size_t SPARE_BYTES {32};
constexpr std::uint32_t CANARY {0xCAFEBABE};

// 36 characters: too long for ALERT_BYTES
const char* const ALERT {"OVERHEAT WARNING ON SENSOR CHANNEL 0"};

// A text buffer with a known value right behind it in memory. If the text runs over
// its end, the canary changes. The spare bytes take the rest, so the program lives on.
struct GuardedFrame
{
    char text[ALERT_BYTES];
    std::uint32_t canary;
    char spare[SPARE_BYTES];
};

// TODO 2: this takes a std::string now. Make it take a std::string_view. Return true
//         if the command is "LED_ON" or "LED_OFF".
bool is_led_command(std::string_view command)
{
    return command == "LED_ON" || command == "LED_OFF";
}

const char* yes_no(bool value)
{
    return value ? "yes" : "no";
}

int main()
{
    stdio_init_all();
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    const char* const on_command {"LED_ON"};
    auto cycle {0U};

    while (true)
    {
        std::printf("\nCycle %u\n", cycle);
        const char* const suffix {cycle % ON_EVERY == 0 ? "ON" : "OFF"};

        // The C way: the buffer has a fixed size and the code must count what still fits.
        char c_command[COMMAND_BYTES] {"LED_"};
        std::strncat(c_command, suffix, sizeof(c_command) - std::strlen(c_command) - 1);

        bool c_match {false};
        std::string cpp_command {"LED_"};
        bool cpp_match {false};

        // TODO 1: set c_match to true if c_command and on_command hold the same text.
        c_match = std::strcmp(c_command, on_command) == 0;

        cpp_command += suffix;
        cpp_match = std::strcmp(cpp_command.c_str(), on_command) == 0;
        //         Add suffix to cpp_command. Set cpp_match the same way as c_match.

        std::printf("char[]:      \"%s\" match: %s\n", c_command, yes_no(c_match));
        std::printf("std::string: \"%s\" match: %s\n", cpp_command.c_str(),
                    yes_no(cpp_match));
        gpio_put(LED_PIN, cpp_match);

        std::printf("LED command? char[]: %s, std::string: %s, \"PING\": %s\n",
                    yes_no(is_led_command(c_command)),
                    yes_no(is_led_command(cpp_command)), yes_no(is_led_command("PING")));

        GuardedFrame frame {"", CANARY, ""};
        int needed {0};
        std::string full_alert {};

        // Step 6: the bad copy
        // std::strcpy(frame.text, ALERT);

        // TODO 3: write "#<cycle>: <ALERT>" into frame.text and never past its end.
        //         Keep the length that the whole text needs in needed. Build the same
        //         text in full_alert.
        needed = std::snprintf(nullptr, 0, "#%u: %s", cycle, ALERT);

        std::snprintf(frame.text, sizeof(frame.text), "#%u: %s", cycle, ALERT);

        full_alert = "#" + std::to_string(cycle) + ": " + ALERT;

        std::printf("char[%u]:    \"%s\" needed: %d\n",
                    static_cast<unsigned>(sizeof(frame.text)), frame.text, needed);
        std::printf("std::string: \"%s\" size: %u\n", full_alert.c_str(),
                    static_cast<unsigned>(full_alert.size()));
        std::printf("canary: 0x%X, %s\n", static_cast<unsigned>(frame.canary),
                    frame.canary == CANARY ? "intact" : "CORRUPTED");

        ++cycle;
        sleep_ms(CYCLE_MS);
    }
}
