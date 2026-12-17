#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led.h"

void app_main(void)
{
    Led_Init();
    while (1)
    {
        Led_Flash(50); // 每 50 次调用翻转一次
        vTaskDelay(pdMS_TO_TICKS(10)); // 每次调用后约等待 10ms
    }
}
