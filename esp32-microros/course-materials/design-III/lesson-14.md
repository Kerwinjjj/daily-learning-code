# 第14次课：整体架构闭环与路径生命周期管理

**日期：** 2026-10-21

## 当前节点结构
- `vehicle_state_manager`：整车状态机。
- `path_tracker`：路径跟踪控制。
- `cmd_arbiter`：最终速度指令仲裁。
- `path_manager`：路径生成、路段管理。

## 观察到的问题
- 跑完一圈后 `path_finished` 仍为 true，状态机 RESET 后路径跟踪节点没有真正复位，因此小车不再运动。
- RESET 可能从当前段重新执行，而不是明确地重新生成任务或恢复剩余路径。
- 状态机缺少路径完成、路径重置、暂停、继续和中途恢复的完整反馈。

## 架构改进方向
需要让 path_tracker 明确反馈当前段、路径完成状态、是否可重置及是否支持中途恢复。path_manager 管理路径生命周期，vehicle_state_manager 负责模式切换，cmd_arbiter 负责唯一速度出口。

## 路径生命周期
明确区分 START、PAUSE、RESET、RESUME、NEXT_LAP 等命令的语义。RESET 应同时复位状态机和路径管理器内部任务状态；碰撞暂停后应保留当前段索引和恢复所需信息。

## 关键结论
状态机回到 FOLLOW_PATH 并不代表路径执行器已经准备好。必须建立节点之间的显式状态反馈和闭环协议。
