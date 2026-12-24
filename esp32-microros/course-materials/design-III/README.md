# 综合设计 III · 课程资料

[返回课程资料目录](../README.md)

本目录收录 2026 年秋季综合设计 III 阶段课程资料。讲义由课堂 Word 文档整理为 Markdown 检索版，保留主要正文、命令、参数与代码片段；原 Word 中的截图、复杂公式、嵌入对象及部分附件可能未包含，重要实验请结合原始资料和实际工程核对。

## 课程讲义

- [lesson-01](./lesson-01.md)
- [lesson-02](./lesson-02.md)
- [lesson-03](./lesson-03.md)
- [lesson-04](./lesson-04.md)
- [lesson-05](./lesson-05.md)
- [lesson-07](./lesson-07.md)
- [lesson-08](./lesson-08.md)
- [lesson-09](./lesson-09.md)
- [lesson-10](./lesson-10.md)
- [lesson-11](./lesson-11.md)
- [lesson-12](./lesson-12.md)
- [lesson-13](./lesson-13.md)
- [lesson-14](./lesson-14.md)
- [lesson-15](./lesson-15.md)
- [lesson-16](./lesson-16.md)
- [lesson-17-18](./lesson-17-18.md)
- [lesson-19-20](./lesson-19-20.md)
- [lesson-20-debug](./lesson-20-debug.md)
- [lesson-21](./lesson-21.md)
- [lesson-22](./lesson-22.md)

## 课次说明

本次收到 20 份 Word 资料，包含第1～5次、第7～16次、第17～18次、第19～20次、第20次调试指导、第21～22次。第6次课未收到资料；第19～20次与第20次调试指导分别保留为独立文档。

## 学习主线

1. **底盘与定位基础：** ESP32 固件、轮径/轮距、里程计、IMU、EKF、TF 与标定。
2. **碰撞检测：** IMU 基线校准、滤波、时间戳检查、冲击窗口与停车判决。
3. **系统架构：** path_manager、path_tracker、vehicle_state_manager、cmd_arbiter。
4. **避障：** 碰撞停车后的局部绕行与速度源切换。
5. **路径恢复：** rejoin_node 选择恢复路段、对齐目标并恢复剩余路径。
6. **综合调试：** 完成碰撞→停车→避障→恢复→继续赛道的闭环验证。

## 节点关系概览

```text
ESP32: /imu, /odom_raw
          |
          v
      EKF: /odom_filtered
          |
          +--------------------+
          |                    |
    path_tracker         collision_detector
          |                    |
    /cmd_vel_path       /collision_event
          |                    |
          +------ vehicle_state_manager
                         |
      path_manager <-----+
          |
     avoid_node ---- /cmd_vel_avoid
          |
      rejoin_node --- /cmd_vel_rejoin
          |
       cmd_arbiter
          |
       /cmd_vel
          |
         ESP32
```

实际话题和节点名称以当前工作空间代码为准；示意图表达职责关系，不代表所有节点都直接互相订阅。
