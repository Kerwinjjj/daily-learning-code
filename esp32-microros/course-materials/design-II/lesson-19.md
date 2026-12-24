# 第19次课：继续分析实际小车 IMU 融合问题

**时间：** 2026-05-09（第10周）

## 本次要解决的问题

1. 实际小车 `/imu`、`/odom` 数据存在较明显的高频噪声。
2. 检查 `/odom_filtered` 的发布频率是否达到预期。
3. EKF 报错 `Failed to meet update rate!`，提示更新计算耗时超过设定周期。

## 调整方向与配置

尝试过 `imu_filter_madgwick` 对原始 IMU 做姿态滤波，但本阶段记录的方案最终放弃该节点，退回 EKF 直接接收 `/imu`，并调整 EKF 配置。

记录中的一组参数：

```yaml
ekf_filter_node:
  ros__parameters:
    frequency: 15.0
    two_d_mode: true
    publish_tf: true
    odom_frame: odom
    base_link_frame: base_footprint
    world_frame: odom
    odom0: /odom
    odom0_config: [true, true, false,
                   false, false, true,
                   true, true, false,
                   false, false, true]
    odom0_differential: false
    odom0_relative: true
    imu0: /imu
    imu0_config: [false, false, false,
                  false, false, false,
                  false, false, false,
                  false, false, true]
    imu0_differential: false
    imu0_relative: true
    imu0_remove_gravitational_acceleration: true
```

此配置只融合 IMU 的 Z 轴角速度，不融合 orientation。实际参数应以当前固件发布内容、坐标系和协方差为准。

## IMU 陀螺零偏校准

小车静止时采集多次陀螺仪读数，计算均值作为零偏。示例：

```c
void calibrate_imu_gyro_bias(void)
{
    ESP_LOGI(TAG, "Calibrating IMU gyro bias... KEEP ROBOT STILL!");
    float sum_x = 0, sum_y = 0, sum_z = 0;

    vTaskDelay(pdMS_TO_TICKS(2000));  // 等待传感器稳定

    for (int i = 0; i < CALIB_SAMPLES; i++) {
        float raw[3];
        Icm42670p_Get_Gyro_dps(raw);
        sum_x += raw[0];
        sum_y += raw[1];
        sum_z += raw[2];
        vTaskDelay(pdMS_TO_TICKS(CALIB_DELAY_MS));
    }

    gyro_bias_x = sum_x / CALIB_SAMPLES;
    gyro_bias_y = sum_y / CALIB_SAMPLES;
    gyro_bias_z = sum_z / CALIB_SAMPLES;
}
```

在每次 IMU 数据更新时扣除对应零偏。注意确认驱动输出单位，若输出为 DPS，发布 ROS 消息前还需要按接口要求转换为 rad/s。

## 协方差设置原则

- 若固件没有解算姿态，不能把默认 orientation 四元数伪装成有效姿态；应在 EKF 中禁用 orientation 融合，并正确表达其无效性。
- 对角速度和加速度协方差应依据静止噪声、动态测试估计，不应随意填写过小数值。
- 里程计 pose/twist 协方差也应反映实际测量可信度。

## 频率与验证

记录中的频率示例：`/odom` 约 20 Hz、`/imu` 约 47 Hz、`/odom_filtered` 约 15–20 Hz。用下列命令复核当前系统：

```bash
ros2 topic hz /odom
ros2 topic hz /imu
ros2 topic hz /odom_filtered
ros2 topic echo /odom_filtered --once --field pose.pose.orientation
ros2 topic echo /odom_filtered --once --field twist.twist.angular.z
```

调整后曾观察到融合方向箭头较稳定，小车基本能完成简单路径，但仍需继续验证噪声、零偏、协方差和实际轨迹精度。
