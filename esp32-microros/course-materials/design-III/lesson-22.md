# 第22次课：终极赛道任务完成与系统复盘

**日期：** 2026-11-18

## 当前整体节点结构
- `vehicle_state_manager`：整车状态机，支持 COLLISION_STOP、AVOID_PREPARE、AVOIDING、REJOIN_PATH、FOLLOW_PATH 等状态。
- `path_manager_node`：路径段生成与生命周期管理。
- `path_tracker_node`：直线/圆弧路径跟踪。
- `cmd_arbiter`：选择当前状态对应的速度指令源并发布底盘速度。
- `collision_detector_node`：检测碰撞并发布 `/collision_event`。
- `avoid_node`：执行避障并发布 `/avoid_done`。
- `rejoin_node`：恢复剩余路径并发布 `/rejoin_done`。

## 课堂观察与待优化问题
1. 多节点同时运行时日志太多，启动步骤复杂，调试场地要求较高。
2. avoid_node 与 rejoin_node 需要独立测试辅助程序。
3. 需要完成碰撞、避障、恢复和剩余路径的联合调试。
4. path_tracker 在 180°转弯接直线时可能出现 S 型多余摆动。
5. 避障和恢复本质上也是路段行驶，可研究复用 path_tracker 的段级控制能力。
6. 原地旋转的角度精度受打滑影响，应对比角速度、旋转策略与实际转角。
7. 轮胎摩擦、负载、轮距和轮径都会影响运动精度。
8. EKF 融合配置及 /odom_raw、/imu 协方差需要通过数据验证后再调整。

## 综合验收建议
在可控场地多次运行终极赛道，分别记录无碰撞和有碰撞时的轨迹、碰撞事件、停车时间、绕行结果、恢复目标、路径完成率和终点误差。最终评价应关注稳定性、准确性和重复性，而不只是单次成功。
