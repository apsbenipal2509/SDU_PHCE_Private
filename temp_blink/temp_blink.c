
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"
#include "hardware/gpio.h"

int main() {
    stdio_init_all();

    gpio_init(7);
    gpio_set_dir(7, GPIO_OUT);

    printf("BUILD: FLASH\n");

    adc_init();
    adc_set_temp_sensor_enabled(true);
    adc_select_input(4);

    while (true) {
        uint16_t raw = adc_read();
        const float voltage = raw * 3.3f / (1 << 12);
        const float temp_c = 27.0f - (voltage - 0.706f) / 0.001721f;

        int delay_ms = static_cast<int>(1000 - 50 * (temp_c - 20));

        if (delay_ms < 100) delay_ms = 100;
        if (delay_ms > 950) delay_ms = 950;

        sleep_ms(500);

        printf("temp = %.2f C, raw = %u\n", temp_c, raw);

        gpio_put(7, true);
        sleep_ms(delay_ms);
        gpio_put(7, false);
        sleep_ms(delay_ms);
    }

    return 0;
}
