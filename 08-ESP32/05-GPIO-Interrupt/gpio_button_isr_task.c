/*
 * ESP-IDF GPIO 外部中断示例
 * 按键下降沿触发 ISR，ISR 通知 task，task 中进行消抖和处理。
 */
#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define BUTTON_GPIO GPIO_NUM_0  /* 示例引脚，使用前请按板卡修改 */

static const char *TAG = "GPIO_ISR";
static TaskHandle_t button_task_handle = NULL;

/* ISR 中只做快速通知，不进行耗时操作。 */
static void IRAM_ATTR button_isr_handler(void *arg)
{
    BaseType_t high_task_woken = pdFALSE;
    vTaskNotifyGiveFromISR(button_task_handle, &high_task_woken);

    if (high_task_woken == pdTRUE) {
        portYIELD_FROM_ISR();
    }
}

static void button_task(void *arg)
{
    while (1) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        /* 简单消抖示例；实际项目应结合硬件和按键特性设计。 */
        vTaskDelay(pdMS_TO_TICKS(30));
        ESP_LOGI(TAG, "Button interrupt received");
    }
}

void app_main(void)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = 1ULL << BUTTON_GPIO,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_NEGEDGE,
    };
    ESP_ERROR_CHECK(gpio_config(&io_conf));

    xTaskCreate(
        button_task,
        "button_task",
        3072,
        NULL,
        5,
        &button_task_handle
    );

    ESP_ERROR_CHECK(gpio_install_isr_service(0));
    ESP_ERROR_CHECK(
        gpio_isr_handler_add(BUTTON_GPIO, button_isr_handler, NULL)
    );
}
