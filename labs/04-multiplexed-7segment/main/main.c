#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define sh GPIO_NUM_7
#define st GPIO_NUM_6
#define ds GPIO_NUM_4
#define DIG2 GPIO_NUM_10
#define DIG1 GPIO_NUM_11
#define DIG3 GPIO_NUM_13
#define DIG4 GPIO_NUM_14

// static int num = 1234;

// uint8_t digits[4];

// void split_digit(int num, uint8_t *digits)
// {
//     while (num > 0)
//     {
//         for (int i = 3; i >= 0; i--)
//         {
//             digits[i] = num % 10;
//             num /= 10;
//         }
//     }
// }

void app_main()
{
    uint8_t n[4] = {0x02, 0x12, 0x00, 0x10};
    gpio_reset_pin(st);
    gpio_reset_pin(sh);
    gpio_reset_pin(ds);
    gpio_reset_pin(DIG1);
    gpio_reset_pin(DIG2);
    gpio_reset_pin(DIG3);
    gpio_reset_pin(DIG4);


    gpio_set_direction(st, GPIO_MODE_OUTPUT);
    gpio_set_direction(sh, GPIO_MODE_OUTPUT);
    gpio_set_direction(ds, GPIO_MODE_OUTPUT);
    gpio_set_direction(DIG1, GPIO_MODE_OUTPUT);
    gpio_set_direction(DIG2, GPIO_MODE_OUTPUT);
    gpio_set_direction(DIG3, GPIO_MODE_OUTPUT);
    gpio_set_direction(DIG4, GPIO_MODE_OUTPUT);

    printf("printing two digits !\n");
    while (true)
    {
        
        for (int j = 0; j < 4; j++)
        {
            gpio_set_level(st, 0);
            for (int i = 7; i >= 0; i--)
            {
                gpio_set_level(sh, 0);
                gpio_set_level(ds, ((n[j] >> i) & 0x01));
                gpio_set_level(sh, 1);
            }
            gpio_set_level(st, 1);

            switch (j)
            {
            case 0:
                gpio_set_level(DIG1, 1);
                vTaskDelay(pdMS_TO_TICKS(1000));
                gpio_set_level(DIG1, 0);
                break;
            case 1:
                gpio_set_level(DIG2, 1);
                vTaskDelay(pdMS_TO_TICKS(1000));
                gpio_set_level(DIG2, 0);
                break;
            case 2:
                gpio_set_level(DIG3, 1);
                vTaskDelay(pdMS_TO_TICKS(1000));
                gpio_set_level(DIG3, 0);
                break;
            case 3:
                gpio_set_level(DIG4, 1);
                vTaskDelay(pdMS_TO_TICKS(1000));
                gpio_set_level(DIG4, 0);
                break;
            }
        }
    }
}
