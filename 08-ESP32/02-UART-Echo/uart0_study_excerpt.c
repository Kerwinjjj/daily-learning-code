// UART0 学习片段：依据亚博智能教程中用户贴出的代码整理。
// 依赖原工程提供的 UART 引脚宏、RX0_BUF_SIZE、RingBuffer API 和任务声明。
// 此文件不是独立可编译的完整工程。

#include <stdint.h>
#include <stdlib.h>
#include "esp_log.h"
#include "driver/uart.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// 原工程需要提供的对象与声明：
// UART0_GPIO_TXD, UART0_GPIO_RXD, RX0_BUF_SIZE, uart0_ringbuf, RingBuffer_*()
// TAG 日志标签，以及 Uart0_Rx_Task 任务前向声明。

/*
void Uart0_Init(void)
{
    const uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };
    uart_driver_install(UART_NUM_0, RX0_BUF_SIZE * 2, 0, 0, NULL, 0);
    uart_param_config(UART_NUM_0, &uart_config);
    uart_set_pin(UART_NUM_0, UART0_GPIO_TXD, UART0_GPIO_RXD,
                 UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

    RingBuffer_Init(&uart0_ringbuf, RX0_BUF_SIZE);

    // 原教程使用 configMAX_PRIORITIES 作为任务优先级。
    // 有效优先级通常是 0..configMAX_PRIORITIES-1，需检查并修正。
    xTaskCreate(Uart0_Rx_Task, "Uart0_Rx_Task", 5 * 1024,
                NULL, configMAX_PRIORITIES, NULL);
}

static void Uart0_Rx_Task(void *arg)
{
    ESP_LOGI(TAG, "Start Uart0_Rx_Task with core:%d", xPortGetCoreID());
    uint16_t temp_len = 255;
    uint8_t *temp_data = (uint8_t *)malloc(temp_len); // 真实项目需检查 NULL

    while (1) {
        const int rxBytes = uart_read_bytes(UART_NUM_0, temp_data,
                       temp_len, 1 / portTICK_PERIOD_MS);
        if (rxBytes > 0) {
            for (int i = 0; i < rxBytes; i++) {
                RingBuffer_Push(&uart0_ringbuf, temp_data[i]);
            }
        }
        vTaskDelay(pdMS_TO_TICKS(1));
    }
    // 原教程此处在无限循环后，正常无法执行：
    free(temp_data);
    vTaskDelete(NULL);
}

int Uart0_Send_Data(uint8_t *data, uint16_t len)
{
    const int txBytes = uart_write_bytes(UART_NUM_0, data, len);
    return txBytes;
}

int Uart0_Send_Byte(uint8_t data)
{
    uint8_t data1 = data;
    const int txBytes = uart_write_bytes(UART_NUM_0, &data1, 1);
    return txBytes;
}

uint16_t Uart0_Available(void)
{
    return RingBuffer_Get_Used_Count(&uart0_ringbuf);
}

uint8_t Uart0_Read(void)
{
    return RingBuffer_Pop(&uart0_ringbuf);
}

void Uart0_Clean_Buffer(void)
{
    RingBuffer_Clean_Queue(&uart0_ringbuf);
}
*/
