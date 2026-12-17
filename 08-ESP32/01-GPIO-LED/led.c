#include "led.h"
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

// 亚博智能示例：Led_Flash() 需由外部每约 10ms 调用一次。
// interval=50 表示累计调用 50 次后切换一次 LED 状态。
void Led_Flash(uint16_t interval)
{
    static uint16_t state = 0;
    static uint16_t count = 0;
    count++;
    if (count >= interval)
    {
        count = 0;
        state = (state + 1) % 2;
        Led_State(state);
    }
}

void Led_Init(void)
{
    gpio_config_t io_conf = {0};
    io_conf.intr_type = GPIO_INTR_DISABLE;
    io_conf.mode = GPIO_MODE_OUTPUT;
    io_conf.pin_bit_mask = (1ULL << LED_GPIO);
    io_conf.pull_down_en = 0;
    io_conf.pull_up_en = 0;
    gpio_config(&io_conf);
    Led_Off();
}

void Led_On(void)
{
    gpio_set_level(LED_GPIO, LED_ACTIVE_LEVEL);
}

void Led_Off(void)
{
    gpio_set_level(LED_GPIO, !LED_ACTIVE_LEVEL);
}

void Led_State(uint8_t state)
{
    if (state == 0)
        gpio_set_level(LED_GPIO, !LED_ACTIVE_LEVEL);
    else
        gpio_set_level(LED_GPIO, LED_ACTIVE_LEVEL);
}
