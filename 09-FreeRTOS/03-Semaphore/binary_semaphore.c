/*
 * FreeRTOS 二值信号量 Give/Take 示例（ESP-IDF）
 */
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

static SemaphoreHandle_t event_semaphore = NULL;

static void Event_Task(void *arg)
{
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));

        /* 模拟事件发生，释放二值信号量。 */
        xSemaphoreGive(event_semaphore);
        printf("Event_Task: give semaphore\n");
    }
}

static void Worker_Task(void *arg)
{
    while (1) {
        /* 没有事件时阻塞；收到信号后继续执行。 */
        if (xSemaphoreTake(event_semaphore, portMAX_DELAY) == pdTRUE) {
            printf("Worker_Task: event received\n");
        }
    }
}

void app_main(void)
{
    event_semaphore = xSemaphoreCreateBinary();
    if (event_semaphore == NULL) {
        printf("Semaphore create failed\n");
        return;
    }

    xTaskCreate(Event_Task, "Event_Task", 2048, NULL, 5, NULL);
    xTaskCreate(Worker_Task, "Worker_Task", 2048, NULL, 5, NULL);
}
