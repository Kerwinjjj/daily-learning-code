# 第2次课：重新梳理固件、EKF 配置与路径控制节点

**日期：** 2026-09-02

## 本次任务
重新理解 ESP32 固件、ekf.yaml 和 ROS 2 路径控制节点之间的数据链路，为后续标定和碰撞检测建立可靠基础。

## 固件修改记录
- 在开机静止阶段采集 IMU 陀螺仪零偏，并在运行时扣除。
- 发布合理的协方差信息。
- 小车停止时不使用 IMU 角速度参与运动估计，降低静止时长期积分漂移的影响。

## 两个关键底盘参数
固件源码位置：
- `components/car_motion/car_motion.h`：`ROBOT_APB`，影响差速转弯角速度/半径。
- `components/motor/motor.h`：`MOTOR_WHEEL_CIRCLE`，影响编码器换算出的行驶距离。

课堂记录中的示例值：
```c
#define ROBOT_APB (0.068f)
#define MOTOR_WHEEL_CIRCLE (146.5)
```
实际使用前必须按底盘实测尺寸确认，不能直接把示例当作所有小车的标准值。

## ROS 2 数据链路
ESP32 发布 `/odom`（后续可能重映射为 `/odom_raw`）和 `/imu`，并订阅 `/cmd_vel`。EKF 融合后提供 `/odom_filtered` 和 TF，路径控制节点依据融合位姿完成预设赛道。
