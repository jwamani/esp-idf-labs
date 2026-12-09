#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "driver/gpio.h"

#define ds GPIO_NUM_4
#define st GPIO_NUM_6
#define sh GPIO_NUM_7

static const uint8_t digit_patterns[10] = {
    0b11000000, // 0 0xC0
    0b11111001, // 1 0xF9
    0b10100100, // 2 0xA4
    0b10110000, // 3 0xB0
    0b10011001, // 4 0x99
    0b10010010, // 5 0x92
    0b10000010, // 6 0x82
    0b11111000, // 7 0xF8
    0b10000000, // 8 0x80
    0b10010000  // 9 0x90
};

void app_main(void)
{
    gpio_reset_pin(ds);
    gpio_reset_pin(st);
    gpio_reset_pin(sh);

    gpio_set_direction(ds, GPIO_MODE_OUTPUT);
    gpio_set_direction(st, GPIO_MODE_OUTPUT);
    gpio_set_direction(sh, GPIO_MODE_OUTPUT);

    while(1) {
        for (int n = 0; n < 10; n++)
        {
            gpio_set_level(st, 0);
            for (int i = 7; i >= 0; i--)
            {
                gpio_set_level(sh, 0);
                gpio_set_level(ds, (digit_patterns[n] >> i) & 0x01);
                gpio_set_level(sh, 1);
            }
            gpio_set_level(st, 1);

            vTaskDelay(pdMS_TO_TICKS(2000));
        }
    }
}
