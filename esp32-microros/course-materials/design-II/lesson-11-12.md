# lesson-11-12

> 课程资料归档：综合设计 II。以下为原 Word 讲义提取的正文；原文中的图片或复杂排版可能未包含在文本提取中。

<PARSED TEXT FOR PAGE: 1 / 4>
第 7 次课（第 4 周）：2026-3-24，周二 1-2 节，二教 403
自己的功能包，自己的小车模型，自己的仿真世界地图，启动以及小车的控制运行？

【实现 Gazebo 仿真环境，以及 RViz2 的可视化实现】（第 2 阶段）
1. 搭建 Gazebo 仿真环境，使用默认的 turtlebot3 的两轮小车模型，在虚拟机中完成 Gazebo
环境配置、启动，并控制小车运动。（第 3 周）
2. 复制、修改、并建立自己的小车模型、以及 gazebo 环境（包括仿真世界），启动
gazebo 环境，运行前期完成的 ROS2 动作控制节点（直行、半圆转弯掉头、再直行、转弯
半圆掉头，理论上回起点）。（第 3 周）
3. 配置 RViz2 可视化工具，保留 gazebo 环境中仿真小车的运动轨迹。 （第 4 周）
4. 实际小车运行与 Gazebo 仿真小车+RViz2 可视化工具可顺利切换，为后续开发加速奠定
基础。（5 周）
【建议 windows 配置 16GB 内存，虚拟机配置 8GB 内存，CPU2-4 个】
-------------------------------------------------------------------------------------------------------------------------------
【第 4 周目标】
   在 Gazebo 中仿真你的 ESP32 两轮差速小车，通过 ROS2 控制其按“直行 1m → 半
圆（R=0.5m）→ 直行 1m → 半圆”轨迹循环运行，并能高精度回到起点。 仿真实现，并
在 RViz2 可视化工具中保留运动轨迹。

Gazebo 仿真环境已经好了，我的 ROS2 控制节点也可以控制小车，并在 Gazebo 仿真世界下
看到运动。启动 RViz2 的可视化工具，以及 TF 变换来监控小车状况。下面，根据已经拥有
的一个自定义的 Gazebo 仿真环境（空世界 + 自定义小车），打通 RViz2 可视化，能同
时看到物理仿真 + 数据轨迹 + 坐标系，极大提升调试效率！

关键点：
（1） RViz2 可视化工具
（2） 已有“自定义的 Gazebo 仿真环境（空世界 + 自定义小车）”                                                                 ---> 基础
（3） ROS2 下坐标系、以及 TF 变换的概念：




结果：在 RViz2 的工具中保留运动轨迹，直观对比运动效果！（Gazebo 无此功能）

1. 保留原来的 my_robot_gazebo 功能包（启动 Gazebo、空世界+自己的两轮小车），复制
     一个 my_robot_gazebo_rviz 功能包，在这个功能包添加启动 RViz2 可视化工具！
（其实就是保留前面的一个版本，用 my_robot_gazebo_rviz 功能包继续）
方法：首先复制 my_robot_gazebo 目录，修改为新的目录名 my_robot_gazebo_rviz
然后对包名做一致性修改：
功能包中的目录名或文件文件名：my_robot_gazebo → my_robot_gazebo_rviz
所有文件中的 my_robot_gazebo → my_robot_gazebo_rviz
(1) package.xml
<PARSED TEXT FOR PAGE: 2 / 4>
<name>my_robot_gazebo_rviz</name> <!-- 修改包名 -->
(2) setup.py
package_name = 'my_robot_gazebo_rviz' # 修改变量值
(3)setup.cfg
修改为：
[develop]
script_dir=$base/lib/my_robot_gazebo_rviz
[install]
install_scripts=$base/lib/my_robot_gazebo_rviz
---------------------------------------------------------------------------------------------------------------------------
修改后对新的功能包编译、运行，进行验证：例如

除开手动修改外，可以尝试命令操作快速检查和替换其它的 my_robot_gazebo？
在 my_robot_gazebo_rviz/ 目录下执行：
grep -r "my_robot_gazebo" .

yahboom@yahboom-VM:my_robot_gazebo_rviz$ grep -r "my_robot_gazebo" .
./setup.py:package_name = 'my_robot_gazebo'
./setup.cfg:script_dir=$base/lib/my_robot_gazebo
./setup.cfg:install_scripts=$base/lib/my_robot_gazebo
./launch/my_robot_empty_world.launch.py:
FindPackageShare('my_robot_gazebo'),
./package.xml: <name>my_robot_gazebo</name>
从上面的查询结果看还有需要替换修改的！

这会列出所有仍引用旧包名的文件。然后用 sed 或编辑器批量替换：
# 替换 launch 文件中的包名
sed -i 's/my_robot_gazebo/my_robot_gazebo_rviz/g' launch/*.py
# 替换 setup.* 文件中的包名
sed -i 's/my_robot_gazebo/my_robot_gazebo_rviz/g' setup.*
# 替换 package.xml 文件中的包名
sed -i 's/my_robot_gazebo/my_robot_gazebo_rviz/g' package.xml
# 修改 my_robot_gazebo 目录名
mv my_robot_gazebo/ my_robot_gazebo_rviz/
# 修改 resource/my_robot_gazebo 文件名（它实际是一个空文件） 【grep 命令查询漏？】
cd ~/ros2_workspace/src/my_robot_gazebo_rviz/resource/
mv my_robot_gazebo my_robot_gazebo_rviz


清理构建缓存（重要）即重新编译！
cd ~/ros2_workspace
colcon build --packages-select my_robot_gazebo_rviz
这样 ROS 2 会将其视为一个全新的独立包。

可以启动对应功能包，验证复制后的功能包正常，方可进入后面阶段！
<PARSED TEXT FOR PAGE: 3 / 4>
启动 g a z e b o 的命令：
c d~ / 2
     10 0
                        _
ox
 p
rt S
 e    _V
      G
      A
      V U
        P
        G       =
                                                                                          3 3
                                                                                                        1
 _                     _ = .
 export LIBGL_ALWAYS_SOFTWARE=
 source install/setup.bash
 ros      2                launch
 _ro
 y
 m t_g
    be
     b
     z
     _rv
     o
     a iz m
          _ro
          y t_e
            b  _w
              ty
               m
               prld
                .la
                o h
                  .p
                  c
                  u
                  ny


测试小车运动控制，发布下面的命令，可以看到小车在 gazebo 仿真环境中的运动！
停止命令：
ros2 topic pub --once /cmd_vel geometry_msgs/msg/Twist "{linear: {x: 0.0, y: 0.0, z: 0.0},
angular: {x: 0.0, y: 0.0, z: 0.0}}"


转圈命令：半径=Vx/Vz=0.2513/1.25637=0.2 m，其中角速度 2π/5，即 5s 一圈
ros2 topic pub --once /cmd_vel geometry_msgs/msg/Twist "{linear: {x: 0.2513, y: 0.0, z: 0.0},
angular: {x: 0.0, y: 0.0, z: 1.25637}}"


直线行驶： 速度 0.1m/s
ros2 topic pub --once /cmd_vel geometry_msgs/msg/Twist "{linear: {x: 0.1, y: 0.0, z: 0.0},
angular: {x: 0.0, y: 0.0, z: 0.0}}"


做的节点代码控制小车运行：
cd ros2_workspace/
source install/setup.bash

ros2 run my_robot_control velocity_publisher1
     --->开环控制（执行后，小车应该完成简单路径）：----> 小车运动与预期一致？ Why?
ros2 run path_controller_pkg path_controller_log2
       --->闭环控制，根据纯里程反馈进行简单控制，完成简单路径：（执行后，小车应该完
成简单路径，这个是启用了里程反馈后的例程）                                                    ----> 小车运动与预期一致？
------------------------------------------------------------------------------------------------------------------
2. 启动 gazebo 仿真同时，启动 RViz2 可视化工具，保留小车运动轨迹！

【你自己是否可以尝试完成这个工作】？ 求助大模型？如何求助？？？？

提示：（1）添加 URDF 文件（核心！）
RViz2 需要 URDF（小车模型描述文件），而原 my_robot_gazebo 可能只有 SDF（Gazebo
仿真使用的小车模型描述文件）。
（2）RViz2 工具的配置文件。RViz2 可以单独运行。例如，可以在 cmd 窗口输入 rviz2 命令
启动。启动后，rviz2 会使用一个默认的配置文件。你可以单独保存，或者修改后保存被以
后使用。试试先运行启动 RViz2 工具？
左键拖到：换视角
右键拖到：放到、缩小，
<PARSED TEXT FOR PAGE: 4 / 4>
shift+左键拖到：平移




File 菜单有配置文件选择！
单独启动 rviz2 没有小车显示，因为没有小车模型文件！

（3）修改 package.xml, setup.py, launch 文件都要修改，如何修改？为何修改？
