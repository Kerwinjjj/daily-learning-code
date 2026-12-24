# 第24次课：继续优化指标——课程教学结束

**时间：** 2026-05-28（第13周）

## 直线段方向符号修正

此前修正版本在连续运行、起点不为零时，仍出现轨迹无法追随、转弯后直线失控等问题。本次记录提出将直线段控制输出从：

```python
w = -w_lat - w_yaw
```

改为：

```python
w = w_lat - w_yaw
```

这是特定坐标定义与误差符号下的修正，部署前必须确认 lateral 正方向、角速度正方向及底盘转向响应，不能脱离代码坐标约定直接照搬。

## 光滑地面参数调整记录

针对办公室较光滑地面，课堂记录建议的试验方向：

| 参数 | 原值 | 建议试验值 | 目的 |
|---|---:|---:|---|
| v0 | 0.15 | 0.10–0.12 | 降低打滑风险 |
| max_w | 1.2 | 0.8–0.9 | 限制急转 |
| curve_speed_gain | 0.6 | 0.8–1.0 | 圆弧段更积极降速 |
| pid_lateral | kp=1.5, ki=0.10, kd=0.55 | kp=1.0, ki=0.05, kd=0.40 | 降低横向过调 |
| pid_yaw | kp=1.1, ki=0.07, kd=0.50 | kp=0.8, ki=0.04, kd=0.35 | 减少方向突变 |
| pid_radius | kp=0.8, ki=0.05, kd=0.45 | kp=0.5, ki=0.03, kd=0.30 | 允许轻微漂移、避免过调 |
| d_filter_alpha | 0.5–0.6 | 0.4 | 加强微分平滑 |
| 段完成阈值 | 0.015 | 0.03 | 避免打滑时反复跨段 |

这些数值是课堂试验建议，必须从低速、安全条件开始验证，并按实测现象逐项调整。

## 期望航向法（单 PID）

另一个方案是将几何引导与动力学控制分离：几何层根据横向偏差计算期望航向，控制层只使用航向 PID 跟踪期望航向。

直线段示例：

```python
yaw_des = dir_line + math.atan2(lateral, L_lookahead)
yaw_err = normalize_angle(yaw_des - yaw)
w = self.pid_yaw.update(yaw_err, self.dt)
```

`L_lookahead` 是前视距离。太小会频繁微调，太大则转向反应迟钝。课堂建议先从约 0.5 m 开始，再小步调整。该方案可先在直线段单独验证，再考虑扩展到圆弧段。

## EKF 与实际轨迹不一致的问题

课堂观察：实际小车转弯半径略大，掉头后实际走出斜直线，但 RViz2 轨迹却接近平行于 X 轴。提出检查 EKF 对 IMU 角速度的融合权重。

注意：不能简单认为“协方差越小，越准确”。过程噪声协方差描述模型不确定性，测量协方差描述传感器不确定性；应依据静止和运动数据估计，并通过 rosbag、外部测量或轨迹重复性验证。

若 IMU 仅提供角速度而未解算 orientation，EKF 应只融合有效的角速度分量；不要把无效的默认四元数当作有效航向测量。

## 课程总结与后续方向

仿真工具仍可用于验证节点、话题、控制逻辑和基本趋势，但仿真与实车在轮胎摩擦、打滑、传感器噪声、机械误差和时序方面存在差异。最终仍需在真实底盘上反复测量、记录、分析和调参。

课程结束不代表算法优化结束。后续重点是改善实车轨迹跟踪、传感器融合可靠性、重复运行精度，并为综合设计 III 做准备。

## 终极赛道示例（相对路径）

课堂记录中的路径由直线与圆弧组成，支持逐段配置距离、半径、角度、方向和速度。例如：

```python
PATH_SEQUENCE = [
    {"type": "straight", "distance": 2.5, "speed": 0.2},
    {"type": "arc", "radius": 0.5, "angle": math.radians(150),
     "direction": "right", "speed": 0.1},
    {"type": "straight", "distance": 0.5, "speed": 0.2},
    {"type": "arc", "radius": 0.5, "angle": math.radians(90),
     "direction": "right", "speed": 0.1},
    {"type": "arc", "radius": 0.5, "angle": math.radians(60),
     "direction": "left", "speed": 0.1},
    {"type": "straight", "distance": 0.5, "speed": 0.2},
    {"type": "arc", "radius": 0.84, "angle": math.radians(63.97),
     "direction": "left", "speed": 0.1},
    {"type": "arc", "radius": 0.5, "angle": math.radians(153.97),
     "direction": "right", "speed": 0.1},
    {"type": "straight", "distance": 0.5, "speed": 0.2},
    {"type": "arc", "radius": 0.5, "angle": math.radians(90),
     "direction": "right", "speed": 0.1},
    {"type": "straight", "distance": 0.5, "speed": 0.2},
]
```
