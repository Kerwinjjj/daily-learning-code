# 第5次课：对比出厂固件与自定义 ESP32 固件

**日期：** 2026-09-14

## 对比目标
使用标准线速度/角速度标定程序测试自定义固件；也尝试将自定义标定节点 `calibrate_node_v9.py` 用于出厂固件，明确固件、launch、EKF 配置之间的依赖关系。

## 共同话题结构
机器人侧发布原始里程计和 IMU，订阅 `/cmd_vel`。系统辅助节点包括 IMU 补充滤波和 robot_localization EKF。

## 标准 bringup
- IMU 补充滤波节点：订阅原始 IMU，发布 `/imu/data`。
- EKF：订阅 `/imu/data` 和 `/odom_raw`，发布融合里程计及 TF。

## 自定义 real.robot.launch.py
启动 EKF、轨迹可视化、机器人模型和静态 TF。EKF 输出重映射为 `/odom_filtered`，路径控制和自定义标定节点使用该话题。

## 关键区别
出厂配置可能通过 IMU 补充滤波提供姿态方向；自定义配置可能只融合 IMU 角速度。两者的 EKF 输入变量、协方差和输出话题不能混为一谈。

## 结论
每套固件都必须匹配相应 launch 与 EKF 配置。调试前先用 `ros2 topic list`、`ros2 topic info` 和 TF 检查确认数据链路。
