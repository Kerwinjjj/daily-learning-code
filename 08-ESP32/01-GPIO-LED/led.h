#pragma once
#include <stdint.h>

// 根据实际亚博智能控制板检查引脚与有效电平。
// 用户运行日志显示 LED GPIO 配置为 GPIO45，但未提供 LED_ACTIVE_LEVEL 定义。
#ifndef LED_GPIO
#define LED_GPIO 45
#endif

#ifndef LED_ACTIVE_LEVEL
#error "请在构建设置或 led.h 中根据板卡电路定义 LED_ACTIVE_LEVEL 为 0 或 1"
#endif

void Led_Init(void);
void Led_On(void);
void Led_Off(void);
void Led_State(uint8_t state);
void Led_Flash(uint16_t interval);
