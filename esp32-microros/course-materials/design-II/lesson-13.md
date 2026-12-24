# lesson-13

> 课程资料归档：综合设计 II。以下为原 Word 讲义提取的正文；原文中的图片或复杂排版可能未包含在文本提取中。

<PARSED TEXT FOR PAGE: 1 / 2>
第 13 次课（第 7 周）：2026-4-14，周二 1-2 节，二教 403
我们进入第三个阶段，预计第 7、8、9 周。（第 10 周仅周二，或持续）
    在 gazebo 的仿真环境下，添加 imu 传感器，并将 imu 传感器与纯里程计数据在 ROS2
下的 ekf 中融合，输出融合后的位姿数据，从而使用这个融合后的数据实现两轮差速小车
的精确控制。
    课程内容在前面已经完成了差速小车在 gazebo 仿真的控制，并可以在 RViz2 工具中画
出小车的运动轨迹。并且实际小车也可以完成 RViz2 下的运动轨迹。现在，我们开始引入
imu。所以，我的基本思路是：
1. 在前面的基础上，修改 sdf 和 urdf 的模型文件，补齐相关 imu 的部分；
2. 添加 ekf 的融合节点完成/imu 和/odom 的融合，输出/odom_filtered 位姿；
3. 修改小车运动路径规划算法，使用融合后的位姿数据进行小车运动仿真环境测试。
（7-8 周）
4.当 gazebo 仿真环境测试完成后，再开始切换到实际小车环境；
5. 在实际小车上，修改固件发布 imu 和纯里程计数据，并订阅速度话题；（8-9 周）
6. 修改 launch 文件和相关配置，包括 ekf；（9-10 周）
7. 实现实际小车下的融合后的运动控制测试验证。（10 周）

-----------------------------------------------------------------------------------------------------------
关于在 Gazebo 仿真环境下引入 IMU 并通过 EKF 进行位姿融合的概要参考（步骤 1-
3）。
第一步：修改模型文件（SDF 与 URDF）
在 ROS 2 和 Gazebo 联合仿真中，SDF 文件负责 物理仿真和传感器数据生成，而 URDF
文件负责 ROS 2 系统内部的 TF 坐标变换和可视化。
  1. 修 改 model.sdf （ Gazebo 侧 ） ： 你 需 要 确 保 模 型 包 含 IMU 传 感 器 插 件 。
      在 model.sdf 中，应包含 imu_link 并加载 libgazebo_ros_imu_sensor.so 插件。
         o 关键配置：将插件的话题重映射为 /imu。
         o 注意：为了避免 TF 冲突，必须在 diff_drive 插件中将 <publish_odom_tf> 设
            置为 false，因为 odom -> base_footprint 的变换后续将由 EKF 节点负责发
            布。
  2. 修改 my_robot.urdf（ROS 2 侧）： 虽然 Gazebo 通过 SDF 发布传感器数据，但
      URDF 必须补齐 imu_link 和 imu_joint，否则 robot_state_publisher 无法发布 IMU 的
      静态 TF，导致 EKF 节点报错“找不到坐标系”。
         o 添加内容：在 URDF 中定义 imu_link（通常为一个小方块），并通过一
            个 fixed 类型的 imu_joint 将其连接到 base_link。
         o 位置一致性：imu_joint 的 <origin> 参数必须与 model.sdf 中的 <pose> 保持
            一致，以确保坐标系对齐。

第二步：添加 EKF 融合节点
推荐使用 ROS 2 标准包 robot_localization 中的 ekf_node，因为它处理协方差矩阵和多传感
器输入非常稳定。
  1. 修 改 package.xml ： 添 加 必 要 的 依 赖 项 ： <depend>robot_localization</depend> 、
     <depend>sensor_msgs</depend> 等。
  2. 创建 EKF 配置文件 config/ekf.yaml：
        o 频率设置：通常设为 20.0Hz 或 30.0Hz1012。
<PARSED TEXT FOR PAGE: 2 / 2>
        o   坐标系配置：设置 odom_frame: odom，base_link_frame: base_footprint（或
            base_link，视 URDF 而定），以及 world_frame: odom。
        o 传感器配置：
                 odom0：订阅 /odom，配置为融合 x, y 位置和 yaw 角速度 13。
                 imu0：订阅 /imu，配置为主要融合 yaw 角速度（vyaw）。
                 重要修改：确保 IMU 配置中开启了 vyaw 融合（对应的布尔值为
                    true），这样 EKF 才能利用 IMU 修正里程计的旋转误差。
  3. 创建启动文件 launch/localization.launch.py ： 编写一个独立的 Launch 文件来启
     动 ekf_node，加载上述 YAML 配置，并将默认输出话题 odometry/filtered 重映射
     为 /odom_filtered。

第三步：修改小车运动控制与仿真测试
在获得融合后的位姿 /odom_filtered 后，需要调整路径规划算法以利用这些更精确的数据。
  1. 修改主启动文件：
       o 在 my_robot_empty_world.launch.py 中包含 localization.launch.py。
       o 修改订阅话题：将路径记录节点（如 odom_to_path）和控制节点的订阅话
         题从原始的 /odom 修改为 /odom_filtered。
  2. 优化控制算法（针对仿真环境）：
       o 已有小车控制算法，修改为订阅/odom_filtered(融合后的数据)
  3. 仿真验证重点：
       o 轨迹重合度：观察小车在完成“直行-180 度转弯-直行-180 度转弯”循环后，
         是否能精确回到起点。
       o TF 树 检 查 ： 运 行 ros2 run tf2_tools view_frames ， 确 认 odom -
         > base_footprint 的发布者是 ekf_filter_node 而非 Gazebo。
       o 数据平滑性：在 RViz2 中对比 /odom 和 /odom_filtered 的路径，融合后的
         路径在小车旋转时应表现得更加稳定 2930。

通过以上步骤，将完成从“纯里程计控制”到“IMU+里程计融合控制”的升级。【Gazebo
仿真】
