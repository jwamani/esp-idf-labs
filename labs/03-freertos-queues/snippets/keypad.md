# keypad

```c
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_rom_sys.h"
#include "esp_random.h"
#include "freertos/queue.h"

#define ROWS 4
#define COLS 4
#define DEBOUNCE_SCANS 3
#define SCAN_PERIOD_MS 10

static const gpio_num_t row_pins[ROWS] = {7, 16, 17, 18};

static const gpio_num_t col_pins[COLS] = {9, 11, 13, 14};

static const char keymap[ROWS][COLS] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}};

static void keypad_init(void)
{
    for (int r = 0; r < ROWS; r++)
    {
        gpio_config_t io = {
            .pin_bit_mask = 1ULL << row_pins[r],
            .mode = GPIO_MODE_OUTPUT, // 0 = pull low, 1 = release
            .pull_up_en = GPIO_PULLUP_DISABLE,
            .pull_down_en = GPIO_PULLDOWN_DISABLE,
            .intr_type = GPIO_INTR_DISABLE,
        };
        gpio_config(&io);
        gpio_set_level(row_pins[r], 1); // idle: released
    }
    for (int c = 0; c < COLS; c++)
    {
        gpio_config_t io = {
            .pin_bit_mask = 1ULL << col_pins[c],
            .mode = GPIO_MODE_INPUT,
            .pull_up_en = GPIO_PULLUP_ENABLE, // default HIGH
            .pull_down_en = GPIO_PULLDOWN_DISABLE,
            .intr_type = GPIO_INTR_DISABLE,
        };
        gpio_config(&io);
    }
}

// Returns the pressed key, or 0 if none (first key found if several).
static char keypad_scan_raw(void)
{
    for (int r = 0; r < ROWS; r++)
    {
        gpio_set_level(row_pins[r], 0); // activate this row
        esp_rom_delay_us(5);            // let the line settle
        for (int c = 0; c < COLS; c++)
        {
            if (gpio_get_level(col_pins[c]) == 0)
            {
                gpio_set_level(row_pins[r], 1);
                return keymap[r][c];
            }
        }
        gpio_set_level(row_pins[r], 1); // release this row
    }
    return 0;
}

static void keypad_task(void *arg)
{
    char last_raw = 0; // what the previous scan saw
    char stable = 0;   // last accepted (debounced) state
    int count = 0;     // consecutive identical scans

    while (1)
    {
        char raw = keypad_scan_raw();

        if (raw == last_raw)
        {
            if (count < DEBOUNCE_SCANS)
                count++;
        }
        else
        {
            last_raw = raw;
            count = 0;
        }

        if (count == DEBOUNCE_SCANS && raw != stable)
        {
            stable = raw;
            if (stable)
                printf("Key pressed: %c\n", stable); // press edge only
        }

        vTaskDelay(pdMS_TO_TICKS(SCAN_PERIOD_MS));
    }
}

void app_main(void)
{
    keypad_init();
    xTaskCreate(keypad_task, "keypad", 2048, NULL, 5, NULL);
}

```
