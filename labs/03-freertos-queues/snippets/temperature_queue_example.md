# Temperature queue example

This is the original `main.c` example, preserved before replacing it with the task-notification example.

```c
#include <stdio.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_random.h"
#include "freertos/queue.h"

#define LED GPIO_NUM_17

QueueHandle_t temp_queue = NULL;
QueueHandle_t alarm_queue = NULL;

void TaskSensor(void *pvParameters)
{
    while (1)
    {
        int reading = 20 + (esp_random() % 20); // Simulated sensor reading between 20 and 39

        printf("Sensor reading: %d\n", reading);
        xQueueSend(temp_queue, &reading, pdMS_TO_TICKS(100));

        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}

void TaskAverage(void *pvParameters)
{
    int sum = 0;
    int count = 0;
    int reading;

    while (1)
    {
        if (xQueueReceive(temp_queue, &reading, portMAX_DELAY) == pdTRUE)
        {
            sum += reading;
            count++;

            if (count == 6)
            {
                float average = (float)sum / count;
                printf("Average Temperature: %.2f C\n", average);
                if (average > 30.0)
                {
                    bool trigger_alarm = true;
                    xQueueSend(alarm_queue, &trigger_alarm, pdMS_TO_TICKS(100));
                }
                sum = 0;
                count = 0;
            }
        }
    }
}

void TaskAlarm(void *pvParameters)
{
    bool alarm_triggered;
    while (1)
    {
        if (xQueueReceive(alarm_queue, &alarm_triggered, portMAX_DELAY) == pdTRUE)
        {
            if (alarm_triggered)
            {
                printf("Alarm Triggered!\n");
                gpio_set_level(LED, 0);
                vTaskDelay(pdMS_TO_TICKS(10000));
                gpio_set_level(LED, 1);
                printf("Alarm Reset.\n");
            }
        }
    }
}

void app_main()
{
    gpio_reset_pin(LED);
    gpio_set_direction(LED, GPIO_MODE_OUTPUT);
    gpio_set_level(LED, 1); // Turn off LED initially

    temp_queue = xQueueCreate(10, sizeof(int));
    alarm_queue = xQueueCreate(2, sizeof(bool));

    xTaskCreate(TaskSensor, "TaskSensor", 2048, NULL, 2, NULL);
    xTaskCreate(TaskAverage, "TaskAverage", 2048, NULL, 3, NULL);
    xTaskCreate(TaskAlarm, "TaskAlarm", 2048, NULL, 4, NULL);
}
```
