# GPIO 外部中断实验

## 学习目标
- 配置输入 GPIO 的中断类型。
- 安装 GPIO ISR service 并注册中断处理函数。
- 理解 ISR 与普通 FreeRTOS task 的区别。
- 使用 task notification 把中断事件交给任务处理。

## 示例
`gpio_button_isr_task.c` 以按键按下（下降沿）为例。ISR 只发送任务通知，任务延时消抖后打印事件。

## 注意
- 示例按键 GPIO 使用 GPIO_NUM_0，仅为示例；请按实际开发板接线更换。
- 输入引脚需要合适的上拉/下拉配置。
- ISR 中不要执行 printf、阻塞延时或复杂业务逻辑。

## 验证状态
学习示例，尚未在用户开发板上独立编译和验证。