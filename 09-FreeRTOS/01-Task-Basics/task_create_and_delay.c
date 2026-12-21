/*
 * FreeRTOS 任务创建与延时示例（ESP-IDF）
 */
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static void Task_A(void *arg)
{
    while (1) {
        printf("Task A running\n");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

static void Task_B(void *arg)
{
    while (1) {
        printf("Task B running\n");
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void app_main(void)
{
    /* 参数依次为：入口函数、任务名、栈大小、参数、优先级、任务句柄。 */
    xTaskCreate(Task_A, "Task_A", 2048, NULL, 3, NULL);
    xTaskCreate(Task_B, "Task_B", 2048, NULL, 3, NULL);
}
