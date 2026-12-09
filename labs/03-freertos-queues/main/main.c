#include <stdio.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_random.h"
#include "freertos/queue.h"
#include "esp_log.h"

#define LED GPIO_NUM_17
#define SENSOR_INTERVAL_MS 5000
#define READINGS_PER_AVERAGE 6
#define ALARM_DURATION_MS 10000

static const char *TAG = "NOTIFICATION_DEMO";
static QueueHandle_t temp_queue;
static TaskHandle_t alarm_task_handle;

static void sensor_task(void *pvParameters)
{
    (void)pvParameters;

    while (1)
    {
        int reading = 20 + (esp_random() % 20); // Simulated sensor reading between 20 and 39

        ESP_LOGI(TAG, "Sensor reading: %d", reading);
        if (xQueueSend(temp_queue, &reading, pdMS_TO_TICKS(100)) != pdPASS)
        {
            ESP_LOGW(TAG, "Could not queue sensor reading");
        }

        vTaskDelay(pdMS_TO_TICKS(SENSOR_INTERVAL_MS));
    }
}

static void average_task(void *pvParameters)
{
    (void)pvParameters;
    int sum = 0;
    int count = 0;
    int reading;

    while (1)
    {
        if (xQueueReceive(temp_queue, &reading, portMAX_DELAY) == pdTRUE)
        {
            sum += reading;
            count++;

            if (count == READINGS_PER_AVERAGE)
            {
                float average = (float)sum / count;
                ESP_LOGI(TAG, "Average temperature: %.2f C", average);
                if (average > 30.0)
                {
                    ESP_LOGW(TAG, "Average is high; notifying alarm task");
                    xTaskNotifyGive(alarm_task_handle);
                }
                sum = 0;
                count = 0;
            }
        }
    }
}

static void alarm_task(void *pvParameters)
{
    (void)pvParameters;

    while (1)
    {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        ESP_LOGW(TAG, "Alarm triggered");
        gpio_set_level(LED, 0); // Active-low LED on
        vTaskDelay(pdMS_TO_TICKS(ALARM_DURATION_MS));
        gpio_set_level(LED, 1); // Active-low LED off
        ESP_LOGI(TAG, "Alarm reset");
    }
}

void app_main(void)
{
    gpio_reset_pin(LED);
    gpio_set_direction(LED, GPIO_MODE_OUTPUT);
    gpio_set_level(LED, 1); // Active-low LED off initially

    temp_queue = xQueueCreate(10, sizeof(int));
    if (temp_queue == NULL)
    {
        ESP_LOGE(TAG, "Failed to create sensor queue");
        return;
    }

    if (xTaskCreate(alarm_task, "alarm_task", 2048, NULL, 4, &alarm_task_handle) != pdPASS ||
        xTaskCreate(average_task, "average_task", 2048, NULL, 3, NULL) != pdPASS ||
        xTaskCreate(sensor_task, "sensor_task", 2048, NULL, 2, NULL) != pdPASS)
    {
        ESP_LOGE(TAG, "Failed to create application task");
        return;
    }

    ESP_LOGI(TAG, "Started; alarm task waits for direct task notifications");
}