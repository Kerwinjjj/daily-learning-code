/*
 * FreeRTOS Queue 生产者/消费者示例（ESP-IDF）
 */
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

static QueueHandle_t data_queue = NULL;

static void Producer_Task(void *arg)
{
    int value = 0;

    while (1) {
        value++;
        if (xQueueSend(data_queue, &value, pdMS_TO_TICKS(100)) == pdPASS) {
            printf("Producer sent: %d\n", value);
        } else {
            printf("Queue full, send timeout\n");
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

static void Consumer_Task(void *arg)
{
    int received_value = 0;

    while (1) {
        /* 队列为空时阻塞等待，不需要忙循环。 */
        if (xQueueReceive(data_queue, &received_value, portMAX_DELAY) == pdPASS) {
            printf("Consumer received: %d\n", received_value);
        }
    }
}

void app_main(void)
{
    data_queue = xQueueCreate(8, sizeof(int));
    if (data_queue == NULL) {
        printf("Queue create failed\n");
        return;
    }

    xTaskCreate(Producer_Task, "Producer", 2048, NULL, 5, NULL);
    xTaskCreate(Consumer_Task, "Consumer", 2048, NULL, 5, NULL);
}
