# main/main.c 的两处修改

保留原工程的 Motor_Init、Wi-Fi、Agent 初始化和订阅注册。确认文件已包含 stdbool.h、stdint.h、esp_timer.h。下面的回调和超时判断均在同一个执行器任务内运行。

## 1. 替换原 twist_Callback，并在函数前声明状态

```c
static int64_t last_cmd_time = 0;
static bool motion_active = false;

void twist_Callback(const void *msgin)
{
    const geometry_msgs__msg__Twist *cmd = msgin;
    last_cmd_time = esp_timer_get_time();
    motion_active = true;
    ESP_LOGI(TAG, "cmd_vel:%.2f, %.2f, %.2f",
             cmd->linear.x, cmd->linear.y, cmd->angular.z);
    Motion_Ctrl(cmd->linear.x, 0, cmd->angular.z);
}
```

原工程通过 rclc_executor_add_subscription 注册回调，ON_NEW_DATA 让执行器收到新消息时调用它。这里直接使用回调参数指向的 Twist 消息，实验原版读取同一订阅的全局 twist_msg。

## 2. 替换注册订阅者之后的执行器循环

保留前面等待 Agent 的连接循环。

```c
while (1) {
    rclc_executor_spin_some(&executor, RCL_MS_TO_NS(20));
    if (motion_active && esp_timer_get_time() - last_cmd_time > 500000) {
        Motion_Stop(STOP_BRAKE);
        motion_active = false;
        ESP_LOGW(TAG, "Command timeout! Motor stopped.");
    }
    usleep(1000);
}
```

esp_timer_get_time 返回微秒。每条消息都会重置计时，包括零速度。超过 500 ms 后调用一次制动函数，下一条指令重新启用检测。20 ms 是执行器等待参数。若任务卡住，这个软件检查也会暂停。它不保证精确制动时间，实车仍需独立断电手段。
