# 第4次课：标准标定例程、odom_raw、EKF 与自定义标定节点

**日期：** 2026-09-09

## 标准 bringup 的节点链路
- ESP32 固件发布原始 IMU 和里程计数据。
- IMU complementary filter 订阅原始 IMU（映射为 `/imu`），发布滤波后的 `/imu/data`。
- robot_localization EKF 订阅 `/imu/data` 与 `/odom_raw`，发布融合里程计及 TF。

## 自定义固件链路
自定义固件发布 `/imu`、`/odom_raw`，订阅 `/cmd_vel`。自定义 launch 可启动 EKF、机器人模型、静态 TF 和轨迹可视化节点。

## 关键问题
标准标定例程依赖 TF 获取位姿。若固件发布的 odom frame、base frame 或 launch 中的 remapping 不一致，TF 树就会断裂，标定程序可能异常退出。

## 排查顺序
1. 检查 launch 文件实际启动的节点。
2. 检查 `/odom_raw`、`/imu`、`/imu/data` 的发布频率和 frame_id。
3. 使用 `view_frames` 检查 TF 树是否从 odom 连通到 base_footprint。
4. 确认 EKF 输入输出话题重映射正确。
5. 在标准例程基础上编写自己的标定节点，避免只依赖出厂固件配置。

## 注意
不要混淆原始里程计、滤波后里程计及不同 launch 使用的话题名称。
