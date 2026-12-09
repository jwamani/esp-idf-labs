# queue example

```c
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include <stdio.h>
#include "esp_log.h"

static const char *TAG = "PRIORITY";

QueueHandle_t testQueue;

TaskHandle_t senderTaskHandle;

void SenderTask(void *pvParameters)
{
    ESP_LOGI(TAG, "Sender stack size before: %d bytes", uxTaskGetStackHighWaterMark(NULL));
    int SentValue = 0;
    while (1)
    {
        SentValue++;
        printf("Sender Task: Sending value %d\n", SentValue);
        xQueueSend(testQueue, &SentValue, portMAX_DELAY);
        vTaskDelay(pdMS_TO_TICKS(1000)); // Send every second

        ESP_LOGI(TAG, "Sender task priority: %d", uxTaskPriorityGet(NULL));
        //stack usage
        UBaseType_t stackUsage = uxTaskGetStackHighWaterMark(NULL);
        ESP_LOGI(TAG, "Sender task stack usage after: %d bytes", stackUsage);
    }
}

void ReceiverTask(void *pvParameters)
{
    int receivedValue = 0;
    while (1)
    {
        if (xQueueReceive(testQueue, &receivedValue, portMAX_DELAY))
        {
            printf("Receiver Task: Received value %d\n", receivedValue);
        }
    }
}

void app_main(void)
{
    testQueue = xQueueCreate(5, sizeof(int));
    if (testQueue == NULL)
    {
        printf("Queue creation failed!\n");
        return;
    }
    xTaskCreate(SenderTask, "Sender Task", 2048, NULL, 1, &senderTaskHandle);
    xTaskCreate(ReceiverTask, "Receiver Task", 2048, NULL, 1, NULL);

    vTaskDelay(pdMS_TO_TICKS(5000));
    vTaskPrioritySet(senderTaskHandle, 2); // Increase priority of sender task

    // print priority
    UBaseType_t senderPriority = uxTaskPriorityGet(senderTaskHandle);
    ESP_LOGI(TAG, "Sender task priority after change: %d", senderPriority);
}
```

```c
#include "stdio.h"
#include "freertos/FreeRTOS.h"
#include "driver/gpio.h"
#include "esp_log.h"

#define seg_a GPIO_NUM_7
#define seg_b GPIO_NUM_16
#define seg_c GPIO_NUM_12
#define seg_d GPIO_NUM_13
#define seg_e GPIO_NUM_14
#define seg_f GPIO_NUM_6
#define seg_g GPIO_NUM_4
#define seg_h GPIO_NUM_11


// active low configuration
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

void display_digit(uint8_t pattern) {
    gpio_set_level(seg_a, (pattern >> 0) & 0x01);
    gpio_set_level(seg_b, (pattern >> 1) & 0x01);
    gpio_set_level(seg_c, (pattern >> 2) & 0x01);
    gpio_set_level(seg_d, (pattern >> 3) & 0x01);
    gpio_set_level(seg_e, (pattern >> 4) & 0x01);
    gpio_set_level(seg_f, (pattern >> 5) & 0x01);
    gpio_set_level(seg_g, (pattern >> 6) & 0x01);
}

void init_gpio() {
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << seg_a) | (1ULL << seg_b) | (1ULL << seg_c) | (1ULL << seg_d) |
                        (1ULL << seg_e) | (1ULL << seg_f) | (1ULL << seg_g) | (1ULL << seg_h),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };

    ESP_ERROR_CHECK(gpio_config(&io_conf));
}

void app_main() {
    ESP_LOGI("7-SEG", "Started");
    gpio_reset_pin(seg_a);
    gpio_reset_pin(seg_b);
    gpio_reset_pin(seg_c);
    gpio_reset_pin(seg_d);
    gpio_reset_pin(seg_e);
    gpio_reset_pin(seg_f);
    gpio_reset_pin(seg_g);

    gpio_set_direction(seg_a, GPIO_MODE_OUTPUT);
    gpio_set_direction(seg_b, GPIO_MODE_OUTPUT);
    gpio_set_direction(seg_c, GPIO_MODE_OUTPUT);
    gpio_set_direction(seg_d, GPIO_MODE_OUTPUT);
    gpio_set_direction(seg_e, GPIO_MODE_OUTPUT);
    gpio_set_direction(seg_f, GPIO_MODE_OUTPUT);
    gpio_set_direction(seg_g, GPIO_MODE_OUTPUT);
    while (1) {
        for (int i = 0; i < 10; i++)
        {
            display_digit(digit_patterns[i]);
            vTaskDelay(pdMS_TO_TICKS(2000));
        }
    }
}

```

## mutex + priority inheritance example

Three tasks with priorities 1, 2 and 3 share a mutex:

- **Low (prio 1)** takes the mutex first and starts a long critical section.
- **High (prio 3)** then blocks on the mutex. FreeRTOS *inherits* its priority onto Low, so Low temporarily runs at prio 3.
- **Mid (prio 2)** is a CPU hog. Because Low is boosted to 3, Mid cannot preempt it — this is what prevents unbounded priority inversion. Without inheritance, Mid would starve Low, which in turn would starve High.
- When Low releases the mutex it drops back to prio 1 and High (still waiting) runs immediately.

`uxTaskPriorityGet(NULL)` is printed by each task so you can watch Low's priority go `1 -> 3 -> 1` in the log.

```c
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include <stdio.h>

SemaphoreHandle_t sharedMutex;

void LowPrioTask(void *pvParameters) {
    while (1) {
        printf("Low  (prio %d): taking mutex...\n", (int)uxTaskPriorityGet(NULL));
        xSemaphoreTake(sharedMutex, portMAX_DELAY);
        // While holding the mutex High blocks on it, so our priority
        // is inherited: it now reads 3 instead of 1.
        printf("Low  (prio %d): holds mutex, doing long work...\n", (int)uxTaskPriorityGet(NULL));
        vTaskDelay(pdMS_TO_TICKS(500)); // long critical section
        printf("Low  (prio %d): releasing mutex\n", (int)uxTaskPriorityGet(NULL));
        xSemaphoreGive(sharedMutex);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void MidPrioTask(void *pvParameters) {
    while (1) {
        // CPU hog at prio 2. Without priority inheritance this task would
        // preempt Low mid-critical-section and delay High even further.
        // With inheritance Low runs at prio 3 here, so Mid must wait.
        printf("Mid  (prio %d): hogging CPU\n", (int)uxTaskPriorityGet(NULL));
        for (volatile int i = 0; i < 5000000; i++) { }
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

void HighPrioTask(void *pvParameters) {
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(200)); // let Low grab the mutex first
        printf("High (prio %d): taking mutex...\n", (int)uxTaskPriorityGet(NULL));
        xSemaphoreTake(sharedMutex, portMAX_DELAY);
        printf("High (prio %d): got mutex, doing quick work\n", (int)uxTaskPriorityGet(NULL));
        xSemaphoreGive(sharedMutex);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void app_main(void)
{
    sharedMutex = xSemaphoreCreateMutex(); // enables priority inheritance
    if (sharedMutex == NULL) {
        printf("Mutex creation failed!\n");
        return;
    }

    xTaskCreate(LowPrioTask, "Low Prio", 2048, NULL, 1, NULL);
    xTaskCreate(MidPrioTask, "Mid Prio", 2048, NULL, 2, NULL);
    xTaskCreate(HighPrioTask, "High Prio", 2048, NULL, 3, NULL);
}
```
