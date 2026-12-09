#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "driver/gpio.h"
#include "esp_log.h"

#define LED_RED GPIO_NUM_10
#define LED_GREEN GPIO_NUM_7
#define LED_BLUE GPIO_NUM_4

static const char *TAG = "RGB_LED";

void app_main(void)
{
    gpio_reset_pin(LED_RED);
    gpio_reset_pin(LED_GREEN);
    gpio_reset_pin(LED_BLUE);

    gpio_set_direction(LED_RED, GPIO_MODE_OUTPUT);
    gpio_set_direction(LED_GREEN, GPIO_MODE_OUTPUT);
    gpio_set_direction(LED_BLUE, GPIO_MODE_OUTPUT);

    ESP_LOGI(TAG, "STARTED");

    while (1)
    {
        /* Red */
        gpio_set_level(LED_RED, 0);
        gpio_set_level(LED_GREEN, 0);
        gpio_set_level(LED_BLUE, 1);
        vTaskDelay(pdMS_TO_TICKS(1000));

        /* Green  */
        gpio_set_level(LED_RED, 1);
        gpio_set_level(LED_GREEN, 0);
        gpio_set_level(LED_BLUE, 0);
        vTaskDelay(pdMS_TO_TICKS(1000));

        /* Blue  */
        gpio_set_level(LED_RED, 1);
        gpio_set_level(LED_GREEN, 1);
        gpio_set_level(LED_BLUE, 0);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}