# 第15次课：路径管理与路径跟踪拆分为独立节点

**日期：** 2026-10-26

## 改造目标
保留原有固定赛道、低速差速车和 `/odom_filtered` 几何误差 + PID 跟踪方法，不改成单纯途径点逼近。把路径生成、段切换和控制职责拆开。

## 节点职责
- `path_manager_node`：解析 PATH_SEQUENCE，生成全局直线/圆弧段，管理当前段。
- `path_tracker_node`：只跟踪当前活动段，保留原有直线和圆弧 PID 控制律。
- `vehicle_state_manager`：管理整车模式。
- `cmd_arbiter`：仲裁最终速度指令。

## 消息接口
在 `path_msgs` 功能包中增加 `Segment` 和 `SegmentStatus`，用于传递当前段几何参数与执行状态。重新编译消息包并 source 工作空间。

```bash
cd ~/ros2_workspace/
colcon build --packages-select path_msgs
source install/setup.bash
```

## 跟踪控制保留
- 直线段：横向误差 PID、航向误差 PID，按原坐标约定组合角速度。
- 圆弧段：半径误差 PID、航向误差 PID、曲率前馈。
- 路径管理器负责段开始、下一段、暂停、恢复和完成状态。

## 为避障与恢复做准备
后续只需在状态机层插入 AVOIDING、REJOIN_PATH 等状态，不必推翻段级跟踪架构。
