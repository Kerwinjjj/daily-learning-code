# 第22次课：写一个节点发布速度话题，控制精度提高了吗？

综合设计 I · 2025-11-18

## 课程目标

开始终极挑战，让小车按预定赛道稳定、准确、快速、重复地运行。虚拟机中编写 ROS 2 节点，发布 `/cmd_vel` 速度话题，控制小车回到起点。

## 创建 ROS 2 Python 功能包

如果尚未创建功能包：

```bash
cd ~/ros2_workspace
ros2 pkg create my_robot_control --build-type ament_python --dependencies rclpy geometry_msgs
```

将 `velocity_publisher1.py` 放到：

```
~/ros2_workspace/my_robot_control/my_robot_control/velocity_publisher1.py
```

在 `setup.py` 中注册可执行入口：

```python
entry_points={
    'console_scripts': [
        'velocity_publisher1 = my_robot_control.velocity_publisher1:main',
    ],
},
```

编译并运行：

```bash
cd ~/ros2_workspace
colcon build --packages-select my_robot_control
source install/setup.bash
ros2 run my_robot_control velocity_publisher1
```

## 速度发布节点示例

下面的节点依次发布四段速度指令，通过设定持续时间控制小车运动：

```python
#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from geometry_msgs.msg import Twist
import time

class VelocityPublisher(Node):
    def __init__(self):
        super().__init__('velocity_publisher')
        self.publisher_ = self.create_publisher(Twist, '/cmd_vel', 10)
        time.sleep(1)  # 等待发布者与订阅者建立连接
        self.execute_sequence()

    def execute_sequence(self):
        """执行四段速度发布序列"""
        steps = [
            # (线速度 linear_x, 角速度 angular_z, 持续时间, 动作说明)
            (0.2513, 0.0, 2.0, "Moving forward"),
            (0.2513, 1.25637, 2.5, "Turning 180 degrees"),
            (0.2513, 0.0, 2.0, "Moving forward again"),
            (0.2513, 1.25637, 2.5, "Turning 180 degrees again"),
        ]

        for i, (linear_x, angular_z, duration, description) in enumerate(steps):
            self.get_logger().info(f'Step {i + 1}: {description}')
            twist_msg = Twist()
            twist_msg.linear.x = linear_x
            twist_msg.linear.y = 0.0
            twist_msg.linear.z = 0.0
            twist_msg.angular.x = 0.0
            twist_msg.angular.y = 0.0
            twist_msg.angular.z = angular_z
            self.publisher_.publish(twist_msg)
            self.get_logger().info(
                f'Published: linear.x={linear_x}, angular.z={angular_z}'
            )
            if i < len(steps) - 1:
                time.sleep(duration)  # 等待当前动作持续时间

        stop_msg = Twist()
        self.publisher_.publish(stop_msg)  # 发布零速度，停止小车
        self.get_logger().info('All steps completed! Publishing stop command.')
        self.destroy_node()
        rclpy.shutdown()

def main(args=None):
    rclpy.init(args=args)
    velocity_publisher = VelocityPublisher()

if __name__ == '__main__':
    main()
```

## 课堂结论

节点依次指定速度命令，并通过延时控制行驶距离。实际效果比手工脚本控制更精确一些，但仍然存在误差；速度越快，误差可能越大。

因此，仅依靠速度和时间控制属于**开环控制**，无法可靠满足精确回到起始点的要求，需要进一步引入里程计反馈与闭环控制。
