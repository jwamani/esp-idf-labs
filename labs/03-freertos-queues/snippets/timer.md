# Timer snippet

```c

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/timers.h"
#include <stdio.h>

TimerHandle_t myTimer;

void TimerCallback(TimerHandle_t xTimer)
{
    printf("Timer fired!\n");
}

void app_main(void)
{
    myTimer = xTimerCreate("myTimer", pdMS_TO_TICKS(1000), pdTRUE, NULL, TimerCallback);
    if (myTimer == NULL) {
        printf("Timer creation failed!\n");
        return;
    }
    xTimerStart(myTimer, 0);

    vTaskDelay(pdMS_TO_TICKS(5000));
    printf("Stopping timer...\n");
    xTimerStop(myTimer, 0);
    vTaskDelay(pdMS_TO_TICKS(2000));
    printf("Done\n");
}
```

```c
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/timers.h"
#include "driver/gpio.h"
#include "esp_log.h"

#define SEG_A_GPIO GPIO_NUM_7
#define TIMER_PERIOD pdMS_TO_TICKS(1000)

static const char *TAG = "TIMER_NOTIFY";
static TaskHandle_t ledTaskHandle;

static void timer_callback(TimerHandle_t timer)
{
    xTaskNotifyGive(ledTaskHandle);
}

static void led_task(void *pvParameters)
{
    bool segment_is_on = false;

    while (1)
    {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        segment_is_on = !segment_is_on;
        gpio_set_level(SEG_A_GPIO, segment_is_on ? 0 : 1);
        ESP_LOGI(TAG, "Timer notified task; segment A is %s", segment_is_on ? "ON" : "OFF");
    }
}

void app_main(void)
{
    gpio_reset_pin(SEG_A_GPIO);
    gpio_set_direction(SEG_A_GPIO, GPIO_MODE_OUTPUT);
    gpio_set_level(SEG_A_GPIO, 1);

    if (xTaskCreate(led_task, "led_task", 2048, NULL, 5, &ledTaskHandle) != pdPASS)
    {
        ESP_LOGE(TAG, "Failed to create display task");
        return;
    }

    TimerHandle_t timer = xTimerCreate("notify_timer", TIMER_PERIOD, pdTRUE, NULL, timer_callback);
    if (timer == NULL || xTimerStart(timer, 0) != pdPASS)
    {
        ESP_LOGE(TAG, "Failed to create or start timer");
        return;
    }

    ESP_LOGI(TAG, "Started periodic timer; segment A toggles every second");
}
```
