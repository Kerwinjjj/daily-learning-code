# 第3次课：标准线速度、角速度标定例程

**日期：** 2026-09-07

## Yahboom 标定例程
线速度标定通过动态参数调节器调整参数，让小车执行直行 1 m，测量实际行驶距离并判断误差。

角速度标定让小车原地旋转 360°，测量实际转角并调整参数。

## 标定例程的依赖
标准例程会启动底盘 bringup、TF、IMU 相关节点及 EKF。标定程序通过 TF 获取小车运动结果，因此 TF 树必须完整。

## 排查命令
```bash
ros2 run tf2_tools view_frames
evince frames.pdf
ros2 topic hz /tf
```

## 本次发现
在自定义 ESP32 固件上，动态参数界面能够打开，但点击 test 后 `calibrate_linear` 或 `calibrate_angular` 报错退出。初步怀疑 TF 变换链不完整，需要检查启动节点、frame_id、TF 发布频率和时间戳。

## 参考资料
- Yahboom 轮式小车底盘学习资料
- MicroROS Robot 控制板资料
- MicroROS ESP32 资料
