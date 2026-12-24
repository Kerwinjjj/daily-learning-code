# 第18次课：实际小车 IMU 融合的初次验证与问题分析

**时间：** 2026-04-30（第9周）

## 实验背景与现象

将 Gazebo 中验证过的里程计 + IMU + EKF 方案移植到实际小车，编译并烧写 ESP32 固件、编译 ROS 2 功能包，启动实际小车的 `real.robot.launch.py`。

分别运行纯里程计和融合里程计反馈控制：

```bash
ros2 run path_controller_pkg path_controller_log2
ros2 run path_controller_pkg path_controller_log2_odom_filtered
```

观察到：纯 `/odom` 反馈基本能完成简单路径，而 `/odom_filtered` 反馈时弯道控制失败；RViz2 中 IMU 坐标箭头不随车头转动；实际 IMU 与 Gazebo 的表现存在差异。

## 问题假设

| 现象 | 需要优先检查的原因 |
|---|---|
| RViz2 中 IMU 箭头不随车头转动 | `/imu` 的 orientation 未更新，可能仍为默认四元数 |
| `/odom_filtered` 方向摆动 | EKF 融合了错误 orientation，或角速度存在零偏/噪声 |
| 实车融合反馈失败、仿真正常 | 仿真 IMU 可能提供理想姿态；实车 ICM42670P 可能只发布原始角速度和加速度 |

以上是排查假设，必须通过话题数据验证，不能仅凭 RViz 现象直接认定 EKF 算法错误。

## IMU 数据检查命令

```bash
ros2 topic echo /imu
ros2 topic echo /imu --field angular_velocity
ros2 topic echo /imu --field linear_acceleration
ros2 topic echo /imu --field orientation --once
ros2 topic echo /imu --field angular_velocity_covariance --once
timeout 5 ros2 topic echo /imu
ros2 topic echo /imu | head -n 50
```

记录一段数据到文件：

```bash
ros2 topic echo /imu > imu_record.txt
```

## 坐标系与安装方向验证

按照 ROS REP-103：X 向前、Y 向左、Z 向上。推动小车并观察角速度符号：

- 绕 Z 轴左转，`angular_velocity.z` 应为正。
- 车头抬起（绕 Y 轴），`angular_velocity.y` 应为正。
- 车身右倾（绕 X 轴），`angular_velocity.x` 应为正。

若轴向或符号不符合约定，需要检查芯片安装方向及固件坐标变换。

## 初步测试结论

实际小车的 `orientation` 没有有效随车体变化，Gazebo 中则正常；实车角速度存在偏置。后续应保存仿真和实车 IMU 数据进行对比，并检查 IMU 发布实现、坐标系、零偏和 EKF 配置。

## 数据可视化

```bash
ros2 run rqt_plot rqt_plot /odom_filtered/twist/twist/angular/z /imu/angular_velocity/z
ros2 run rqt_plot rqt_plot /odom_filtered/twist/twist/angular/z /imu/angular_velocity/z /odom/twist/twist/angular/z
```

可使用 rqt_plot 对比 IMU、原始里程计和融合后的角速度曲线。也可用 rosbag 记录，便于事后分析。
