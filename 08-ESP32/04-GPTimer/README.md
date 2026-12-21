# GPTimer 定时器实验

## 学习目标
- 理解硬件定时器按设定计数值产生 alarm event。
- 理解回调函数在中断上下文执行。
- 学会在回调中通过 FreeRTOS task notification 通知任务，不在 ISR 中做耗时工作。

## 示例
`gptimer_periodic_notify.c` 使用 ESP-IDF GPTimer，每 1 秒产生一次 alarm event，再通知任务打印消息。

## 关键配置
- `resolution_hz = 1000000`：计数分辨率为 1MHz，即 1 tick 约 1us。
- `alarm_count = 1000000`：每 1 秒触发一次。
- `auto_reload_on_alarm = true`：自动重装，实现周期触发。

## 验证状态
学习示例，尚未在用户开发板上独立编译和验证。GPIO/定时器资源请结合具体板卡配置。