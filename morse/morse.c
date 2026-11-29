#include "pico/stdlib.h"
#include <stdbool.h>

// Exercise 4: Morse Code

#define UNIT 200

void dot(void) {
    pico_set_led(true);
    sleep_ms(UNIT);
    pico_set_led(false);
    sleep_ms(UNIT);
}

void dash(void) {
    pico_set_led(true);
    sleep_ms(3 * UNIT);
    pico_set_led(false);
    sleep_ms(UNIT);
}

void play_letter(const char *code) {
    while (*code) {
        if (*code == '.')
            dot();
        else if (*code == '-')
            dash();

        code++;
    }
    sleep_ms(2 * UNIT);
}

int main() {
    stdio_init_all();

    while (true) {
        play_letter("....");    // H
        play_letter(".");       // E
        play_letter(".-..");    // L
        play_letter(".-..");    // L
        play_letter(".--.");    // P
        play_letter("-.-.--");  // !

        sleep_ms(7 * UNIT);
    }
}