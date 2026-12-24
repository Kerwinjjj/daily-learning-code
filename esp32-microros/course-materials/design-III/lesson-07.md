# 第7次课：固件、ROS 2 环境、标定校准与简单赛道

**日期：** 2026-09-21

## 前期阶段目标
确定相对稳定的 ESP32 固件与 EKF 融合配置，提供可信位姿，再验证路径控制算法。

## 固件修改重点
- `sdkconfig`：配置 Wi-Fi、密码和 ROS 2 主机 IP。
- `main/main.c`：将里程计话题调整为 `/odom_raw`。
- `car_motion.c`：检查原本四轮底盘逻辑，按两轮差速底盘修正运动控制和速度计算。
- `car_motion.h`：设置 `ROBOT_APB`。
- `motor.h`：设置 `MOTOR_WHEEL_CIRCLE`。

## 编译烧写
```bash
cd ~/esp/Samples/microros_samples/esp32_diff_drive_fusion/
source ~/esp/esp-idf/export.sh
idf.py build
idf.py flash
```

## 启动 micro-ROS Agent
```bash
docker run -it --rm -v /dev:/dev -v /dev/shm:/dev/shm --privileged --net=host microros/micro-ros-agent:humble udp4 --port 8090 -v4
```

随后启动 ROS 2 bringup，检查 EKF 输出和 TF。注意标准标定程序可能通过 TF 取位姿，而自定义标定程序可能直接订阅 `/odom_filtered`，两者依赖不同。
