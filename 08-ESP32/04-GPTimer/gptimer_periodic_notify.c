/*
 * ESP-IDF 5.x GPTimer 周期定时示例
 * 每 1 秒触发一次 alarm callback，回调通知任务处理。
 */
#include "driver/gptimer.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "GPTIMER";
static TaskHandle_t timer_task_handle = NULL;

/* 定时器回调运行在中断上下文中：只通知任务，不在这里 printf。 */
static bool timer_alarm_callback(
    gptimer_handle_t timer,
    const gptimer_alarm_event_data_t *event_data,
    void *user_ctx)
{
    BaseType_t high_task_woken = pdFALSE;
    vTaskNotifyGiveFromISR(timer_task_handle, &high_task_woken);
    return high_task_woken == pdTRUE;
}

static void timer_event_task(void *arg)
{
    while (1) {
        /* 没有定时器通知时阻塞等待。 */
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        ESP_LOGI(TAG, "1 second timer event");
    }
}

void app_main(void)
{
    gptimer_handle_t timer = NULL;

    xTaskCreate(
        timer_event_task,
        "timer_event_task",
        3072,
        NULL,
        5,
        &timer_task_handle
    );

    gptimer_config_t timer_config = {
        .clk_src = GPTIMER_CLK_SRC_DEFAULT,
        .direction = GPTIMER_COUNT_UP,
        .resolution_hz = 1000000,
    };
    ESP_ERROR_CHECK(gptimer_new_timer(&timer_config, &timer));

    gptimer_event_callbacks_t callbacks = {
        .on_alarm = timer_alarm_callback,
    };
    ESP_ERROR_CHECK(
        gptimer_register_event_callbacks(timer, &callbacks, NULL)
    );

    gptimer_alarm_config_t alarm_config = {
        .alarm_count = 1000000,
        .reload_count = 0,
        .flags.auto_reload_on_alarm = true,
    };
    ESP_ERROR_CHECK(gptimer_set_alarm_action(timer, &alarm_config));

    ESP_ERROR_CHECK(gptimer_enable(timer));
    ESP_ERROR_CHECK(gptimer_start(timer));
}
