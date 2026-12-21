/*
 * FreeRTOS Mutex 保护共享资源示例（ESP-IDF）
 */
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

static SemaphoreHandle_t print_mutex = NULL;
static int shared_counter = 0;

static void Counter_Task(void *arg)
{
    const char *task_name = (const char *)arg;

    while (1) {
        if (xSemaphoreTake(print_mutex, pdMS_TO_TICKS(1000)) == pdTRUE) {
            /* 临界区：同一时刻只允许一个任务访问共享计数器。 */
            shared_counter++;
            printf("%s: shared_counter = %d\n", task_name, shared_counter);

            xSemaphoreGive(print_mutex);
        } else {
            printf("%s: mutex timeout\n", task_name);
        }

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void app_main(void)
{
    print_mutex = xSemaphoreCreateMutex();
    if (print_mutex == NULL) {
        printf("Mutex create failed\n");
        return;
    }

    xTaskCreate(Counter_Task, "Task_A", 2048, "Task_A", 4, NULL);
    xTaskCreate(Counter_Task, "Task_B", 2048, "Task_B", 4, NULL);
}
