# 第20次课：融合后系统调试指导与手动命令

**日期：** 2026-11-11

## 当前系统状态
已加入 avoid_node、rejoin_node、REJOIN_PATH、`/rejoin_request` 和 `/cmd_vel_rejoin`。状态机应支持 AVOID_PREPARE、AVOIDING、REJOIN_PATH，并订阅 `/avoid_done`、`/rejoin_done`；路径管理器处理恢复请求；仲裁器按状态选择速度源。

## 常用任务命令
以下命令需以当前节点实际实现的消息接口为准：

```bash
# 启动路径
ros2 topic pub --once /mission_cmd std_msgs/msg/String "{data: 'START'}"

# 开始下一圈
ros2 topic pub --once /mission_cmd std_msgs/msg/String "{data: 'NEXT_LAP'}"

# 恢复
ros2 topic pub --once /mission_cmd std_msgs/msg/String "{data: 'RESUME'}"

# 暂停
ros2 topic pub --once /mission_cmd std_msgs/msg/String "{data: 'PAUSE'}"

# 复位
ros2 topic pub --once /mission_cmd std_msgs/msg/String "{data: 'RESET'}"
```

## 调试原则
- START：从新任务起点开始，重新生成路径。
- NEXT_LAP：复用已生成的全局路径开始下一圈。
- RESUME：从暂停/碰撞/避障/恢复状态按实现逻辑继续。
- PAUSE：进入安全停车状态。
- RESET：清除任务状态并回到 READY，必须同步复位 path_manager 内部状态。

## 检查项
逐项确认状态机状态、path_manager 当前段、path_tracker 输出、cmd_arbiter 选中的速度源，以及底盘实际运动。不要只凭状态机显示 FOLLOW_PATH 就认定路径执行器已经恢复。
