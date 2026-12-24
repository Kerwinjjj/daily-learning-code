# 第16次课：把碰撞测试代码改造为碰撞检测节点

**日期：** 2026-10-28

## 改造背景
已有路径管理、路径跟踪、速度仲裁和状态机节点；原 `collision_test_node` 是独立测试程序，需要人工输入运动参数，并自行发布 `/cmd_vel`。这与正式架构职责重复。

## 新节点职责
`collision_detector_node.py` 只负责：
- 订阅 IMU 数据并执行碰撞检测。
- 发布 `/collision_event`（Bool，data=true）上报碰撞。
- 保留原有 IMU 标定、滤波、时间戳检查和冲击判决算法。

## 删除的测试功能
- 人工输入直线/圆弧、速度和距离。
- 自己发布 `/cmd_vel`。
- 自己管理 MOVING / DONE 运动流程。
- 检测到碰撞后自行控制整车停车。

## 事件后的系统响应
vehicle_state_manager 收到碰撞事件后切换到 COLLISION_STOP，记录 `/collision_pose`；cmd_arbiter 输出零速度；path_tracker 停止输出；path_manager 暂停当前路径。

## 核心原则
碰撞检测节点不直接控制底盘速度，避免与 cmd_arbiter 冲突。整车停车和模式切换由统一架构处理。
