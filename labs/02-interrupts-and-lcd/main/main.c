#include <stdio.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "freertos/semphr.h"

#define LED_PIN GPIO_NUM_17
#define BUTTON_PIN GPIO_NUM_18

static bool led_state = 0;

static void IRAM_ATTR button_isr_handler(void *arg)
{
    led_state = !led_state;
    gpio_set_level(LED_PIN, led_state);
}

void blink_led(gpio_num_t led_pin, int delay_ms)
{
    while (1)
    {
        gpio_set_level(led_pin, 1);
        vTaskDelay(pdMS_TO_TICKS(delay_ms));
        gpio_set_level(led_pin, 0);
        vTaskDelay(pdMS_TO_TICKS(delay_ms));
    }
}

void led_task(void *arg)
{
    blink_led(LED_PIN, 500);
    vTaskDelete(NULL); // Delete the task when done (though this will never be reached in this example)
}

#define LCD_RS_PIN GPIO_NUM_4 
#define LCD_E_PIN GPIO_NUM_5 
#define LCD_D4_PIN GPIO_NUM_6 
#define LCD_D5_PIN GPIO_NUM_7 
#define LCD_D6_PIN GPIO_NUM_8 
#define LCD_D7_PIN GPIO_NUM_9

void strobe_lcd() {
    gpio_set_level(LCD_E_PIN, 1);
    vTaskDelay(pdMS_TO_TICKS(1)); // Short delay
    gpio_set_level(LCD_E_PIN, 0);
    vTaskDelay(pdMS_TO_TICKS(1)); // Short delay
}

void lcd_send(uint8_t value, int rs) {
    gpio_set_level(LCD_RS_PIN, rs);

    gpio_set_level(LCD_D4_PIN, (value >> 4) & 0x01);
    gpio_set_level(LCD_D5_PIN, (value >> 5) & 0x01);
    gpio_set_level(LCD_D6_PIN, (value >> 6) & 0x01);
    gpio_set_level(LCD_D7_PIN, (value >> 7) & 0x01);
    strobe_lcd();

    gpio_set_level(LCD_D4_PIN, value & 0x01);
    gpio_set_level(LCD_D5_PIN, (value >> 1) & 0x01);
    gpio_set_level(LCD_D6_PIN, (value >> 2) & 0x01);
    gpio_set_level(LCD_D7_PIN, (value >> 3) & 0x01);
    strobe_lcd();
}

void lcd_print_string(const char *str) {
    while (*str) {
        lcd_send(*str++, 1); // Send character with RS=1
    } // explain the *str++ clearly, it dereferences the pointer to get the character, then increments the pointer to point to the next character in the string.
}

void app_main()
{
    gpio_config_t button_config = {
        .pin_bit_mask = (1ULL << BUTTON_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_NEGEDGE};
    gpio_config(&button_config);

    gpio_config_t led_config = {
        .pin_bit_mask = (1ULL << LED_PIN),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE};
    gpio_config(&led_config);

    // led off
    gpio_set_level(LED_PIN, 1);

    // install global isr
    gpio_install_isr_service(0);
    gpio_isr_handler_add(BUTTON_PIN, button_isr_handler, NULL);
    
    
    
    xTaskCreatePinnedToCore(led_task, "led_task", 2048, NULL, 2, NULL, 0);

}