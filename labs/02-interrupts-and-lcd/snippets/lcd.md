# lcd code

```c
#include <stdbool.h>
#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define RS GPIO_NUM_14
#define RW GPIO_NUM_13
#define ENABLE GPIO_NUM_11

#define D0 GPIO_NUM_37
#define D1 GPIO_NUM_36
#define D2 GPIO_NUM_35
#define D3 GPIO_NUM_45
#define D4 GPIO_NUM_48
#define D5 GPIO_NUM_47
#define D6 GPIO_NUM_21
#define D7 GPIO_NUM_20

static void lcd_write_byte(uint8_t value, bool is_data)
{
    gpio_set_level(RS, is_data ? 1 : 0);
    gpio_set_level(RW, 0);

    gpio_set_level(D0, (value >> 0) & 0x01);
    gpio_set_level(D1, (value >> 1) & 0x01);
    gpio_set_level(D2, (value >> 2) & 0x01);
    gpio_set_level(D3, (value >> 3) & 0x01);
    gpio_set_level(D4, (value >> 4) & 0x01);
    gpio_set_level(D5, (value >> 5) & 0x01);
    gpio_set_level(D6, (value >> 6) & 0x01);
    gpio_set_level(D7, (value >> 7) & 0x01);

    gpio_set_level(ENABLE, 1);
    vTaskDelay(pdMS_TO_TICKS(2));
    gpio_set_level(ENABLE, 0);
    vTaskDelay(pdMS_TO_TICKS(2));
}

static void lcd_write_command(uint8_t command)
{
    lcd_write_byte(command, false);
}

static void lcd_write_data(uint8_t data)
{
    lcd_write_byte(data, true);
}

static void lcd_set_cursor(uint8_t row, uint8_t col)
{
    uint8_t address = (row == 0) ? 0x80 : 0xC0;
    lcd_write_command(address + col);
}

static void lcd_init(void)
{
    gpio_reset_pin(RS);
    gpio_reset_pin(RW);
    gpio_reset_pin(ENABLE);

    gpio_reset_pin(D0);
    gpio_reset_pin(D1);
    gpio_reset_pin(D2);
    gpio_reset_pin(D3);
    gpio_reset_pin(D4);
    gpio_reset_pin(D5);
    gpio_reset_pin(D6);
    gpio_reset_pin(D7);

    gpio_set_direction(RS, GPIO_MODE_OUTPUT);
    gpio_set_direction(RW, GPIO_MODE_OUTPUT);
    gpio_set_direction(ENABLE, GPIO_MODE_OUTPUT);

    gpio_set_direction(D0, GPIO_MODE_OUTPUT);
    gpio_set_direction(D1, GPIO_MODE_OUTPUT);
    gpio_set_direction(D2, GPIO_MODE_OUTPUT);
    gpio_set_direction(D3, GPIO_MODE_OUTPUT);
    gpio_set_direction(D4, GPIO_MODE_OUTPUT);
    gpio_set_direction(D5, GPIO_MODE_OUTPUT);
    gpio_set_direction(D6, GPIO_MODE_OUTPUT);
    gpio_set_direction(D7, GPIO_MODE_OUTPUT);

    gpio_set_level(RS, 0);
    gpio_set_level(RW, 0);
    gpio_set_level(ENABLE, 0);

    vTaskDelay(pdMS_TO_TICKS(50));

    // 8-bit mode, 2 lines, 5x8 5x10 font
    lcd_write_command(0x38);
    vTaskDelay(pdMS_TO_TICKS(3000));

    // Display off
    lcd_write_command(0x08);
    vTaskDelay(pdMS_TO_TICKS(5));

    // Clear display
    lcd_write_command(0x01);
    vTaskDelay(pdMS_TO_TICKS(5));

    // Entry mode: cursor moves right, no display shift
    lcd_write_command(0x06);
    vTaskDelay(pdMS_TO_TICKS(2000));

    // Display on, cursor on, blinking on
    lcd_write_command(0x0F);
    vTaskDelay(pdMS_TO_TICKS(1000));
}

static void lcd_print_string(const char *str)
{
    while (*str != '\0') {
        lcd_write_data((uint8_t)*str++);
    }
}

void initialize_task(void *param)
{
    (void)param;

    lcd_init();
    lcd_set_cursor(0, 0);
    lcd_print_string("HELLO");

    lcd_set_cursor(1, 0);
    lcd_print_string("LCD OK");

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void app_main(void)
{
    xTaskCreate(initialize_task, "LCD demo", 2048, NULL, 1, NULL);
}


```

```c
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

// Pin Definitions
#define PIN_RS 19
#define PIN_EN 23

// 4-bit Data Pins: D4 to D7
const int data_pins[4] = {
    GPIO_NUM_4,
    GPIO_NUM_0,
    GPIO_NUM_2,
    GPIO_NUM_15};

#define CMD_MODE 0
#define DATA_MODE 1

// Pulse Enable pin
static void lcd_toggle_enable(void)
{
    gpio_set_level(PIN_EN, 1);
    gpio_set_level(PIN_EN, 0);
}

static void lcd_write_nibble(uint8_t nibble)
{
    for (int i = 0; i < 4; i++)
    {
        gpio_set_level(data_pins[i], (nibble >> i) & 0x01);
    }
    lcd_toggle_enable();
}

// Send one byte to the LCD
static void lcd_send_byte(uint8_t value, uint8_t mode)
{
    // Select command or data mode
    gpio_set_level(PIN_RS, mode);

    // Send the upper and lower nibbles over D4-D7
    lcd_write_nibble((value >> 4) & 0x0F);
    lcd_write_nibble(value & 0x0F);
    vTaskDelay(1);
}

// Send LCD command
void lcd_command(uint8_t cmd)
{
    lcd_send_byte(cmd, CMD_MODE);
    if (cmd == 0x01 || cmd == 0x02)
    {
        vTaskDelay(pdMS_TO_TICKS(2)); // Clear and return home commands need extra delay
    }
}

void lcd_data(uint8_t data)
{
    lcd_send_byte(data, DATA_MODE);
}

// Print a complete string
void lcd_print(const char *str)
{
    // Select data mode
    gpio_set_level(PIN_RS, DATA_MODE);
    while (*str)
    {
        lcd_data(*str++);
    }
}

// Initialize LCD
void lcd_init(void)
{
    gpio_set_level(PIN_RS, 0);
    gpio_set_level(PIN_EN, 0);
    vTaskDelay(pdMS_TO_TICKS(50));

    // Sync sequence in 4-bit nibble mode
    // lcd_write_nibble(0x03);
    // vTaskDelay(1);
    // lcd_write_nibble(0x03);
    // vTaskDelay(1);
    // lcd_write_nibble(0x03);
    // vTaskDelay(1);

    // Switch to 4-bit interface
    lcd_write_nibble(0x02);
    vTaskDelay(1);

    // 4-bit mode, 2 lines, 5x8 font
    lcd_command(0x28);
    lcd_command(0x0C); // Display ON, cursor OFF
    lcd_command(0x01);
    vTaskDelay(1);
    lcd_command(0x06); // Entry mode: cursor increments
}

void app_main(void)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << PIN_RS) | (1ULL << PIN_EN) | (1ULL << data_pins[0]) | (1ULL << data_pins[1]) | (1ULL << data_pins[2]) | (1ULL << data_pins[3]),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE};

    gpio_config(&io_conf);

    // Configure the 4 data pins
    uint64_t data_mask = 0;

    for (int i = 0; i < 4; i++)
    {
        data_mask |= (1ULL << data_pins[i]);
    }

    io_conf.pin_bit_mask = data_mask;
    gpio_config(&io_conf);

    // Initialize LCD
    lcd_init();

    // First row
    lcd_command(0x80);
    lcd_print("WELCOME");

    // Second row
    lcd_command(0xC0);
    lcd_print("TO EMBEDDED");

    // Keep program running
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

```
