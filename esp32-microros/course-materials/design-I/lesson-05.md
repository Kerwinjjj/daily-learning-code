# 第5次课-完成小车准备以及进度规划

[返回课程目录](README.md) · 综合设计 I 课堂讲义正文（公开节选）

> 原文中的图示、附件和个人配置已省略。课堂示例与本项目的测试结果请分开阅读。

控制小车运动

虚拟机安装与启动系统；

microROS控制板配置参数：

配置脚本 (config\_robot.py) 文件：~/config\_robot.py

编辑修改config\_robot.py：

注意：每次打开虚拟机的cmd窗口，有如下显示：

-----------------------

MY\_DOMAIN\_ID: 20

-----------------------

使用 type-C 数据线连接虚拟机/电脑与 microROS 控制板的串口。此时系统弹窗请选择连接到虚拟机上。

在配置状态运行以下命令配置机器人：

        python3 config_robot.py

配置完成后，可以将机器人连接虚拟机 / 电脑的 type-C 数据线移除。

开启代理

          sh ~/start_agent_computer.sh

打开小车电源开关，自动连接代理，连接成功如资料文档图所示。可测试ROS节点：

          ros2 node list

    显示：/YB\_Car\_Node

启动键盘控制程序，终端输入以下命令启动键盘控制程序：

     ros2 run yahboomcar_ctrl yahboom_keyboard

虚拟机代码路径：

/home/yahboom/yahboomcar\_ws/src/yahboomcar\_ctrl/yahboomcar\_ctrl

然后，根据下边说明，按下相对应的按键，即可控制小车运动，

【i】：往前走  【,】：往后退

【l】：右自转  【j】：左自转

【u】：左转  【o】：右转

【m】：左后倒车  【.】：右后到车

5、线速度标定 (yahboom.com)

程序功能说明

小车连接上代理，运行程序，通过动态参数调节器，这里调整参数来校准小车的线速度。标定线速度的直观体现让小车向前直走1米的指令，看看实际跑了多远，是否处于误差范围内。

5、代码解析

源码参考路径（以配套虚拟机为例）：

/home/yahboom/yahboomcar\_ws/src/yahboomcar\_bringup/yahboomcar\_bringup

（calibrate\_linear.py，核心代码如下）

6、角速度标定 (yahboom.com)

1、程序功能说明

小车连接上代理，运行程序，通过动态参数调节器，这里调整参数来校准小车的角速度。标定角速度的直观体现让小车自转360度（一圈）的指令，看看实际转了多少度，是否处于误差范围内。

5、代码解析

源码参考路径（以配套虚拟机为例）：

/home/yahboom/yahboomcar\_ws/src/yahboomcar\_bringup/yahboomcar\_bringup

7、机器人URDF模型 (yahboom.com)

1、程序功能说明

小车连接上代理，运行程序，rviz中会显示URDF模型。

以配套的虚拟机为例，加载URDF和生成一个模拟控制器，终端输入，

    ros2 launch yahboomcar_description display_launch.py

打开rivz显示模型，终端输入，

rviz2

将【Fixed Frame】改成base\_linke，即可显示小车模型，然后，用鼠标调整视角，滑动刚才生成的模拟控制器，即可看的小车的轮胎/相机在变化，

例如： zq\_Joint：控制左前轮

3、代码解析

代码位置（以虚拟机为例），

/home/yahboom/yahboomcar\_ws/src/yahboomcar\_description/launch

Linux操作系统的使用：

Docker开发环境：有多个应用在同一台服务器上运行，可能会有软件的端口占用冲突，现在隔离后就可以独自运行了。能让项目带上环境一起部署。

【倒退进度节点：】

19周-综合I课程答辩

12-13周-课程结束：基本实现简单赛道的完成，例如标准矩形赛道，或标准圆赛道。3次课

11周 小车控制（基于ROS2）    （2次）

1、机器人信息发布 (yahboom.com)

2、机器人键盘控制 (yahboom.com)

4、机器人状态估计 (yahboom.com)

5、线速度标定 (yahboom.com)

6、角速度标定 (yahboom.com)

7、机器人URDF模型 (yahboom.com)

--------------------------------------

10周MicroROS ， 2次课

1、发布话题 (yahboom.com)

2、订阅话题 (yahboom.com)

6、订阅速度控制话题 (yahboom.com)

7、发布速度话题 (yahboom.com)

10、自定义传输方式 (yahboom.com)

------------------------------

7-8-9周： ROS2 （9周安排1次中期交流）

1、ROS2简介 (yahboom.com)         第7周 （2次）

2、ROS2安装Humble (yahboom.com)        默认虚拟机已安装？

3、ROS2集成开发环境搭建 (yahboom.com)   git工具，vscode(windows?)

4、ROS2工作空间 (yahboom.com)

5、ROS2功能包 (yahboom.com)      第8周（2次）

6、ROS2节点 (yahboom.com)

7、ROS2话题通讯 (yahboom.com)

8、ROS2服务通讯 (yahboom.com)

9、ROS2动作通讯 (yahboom.com)

10、ROS2自定义接口消息 (yahboom.com)   第9周 （1），另外安排一次中期交流

11、ROS2参数服务案例 (yahboom.com)

-------------------------

6周（1次）

4-5周-ESP32基础例程：点LED灯、串口通讯、驱动电机、读取电机编码器数据、PID控制电机速度、继续人运动学分析与理论、读取IMU数据（可选） 【5次课】

1、点亮LED灯 (yahboom.com)   第4周   （1次）

4、串口通讯 (yahboom.com)              （1次）

7、驱动电机 (yahboom.com)     第5周    （1次）

8、读取电机编码器数据 (yahboom.com)

9、PID控制电机速度 (yahboom.com)   第5周   （1次）    国庆前

10、机器人运动学分析与理论 (yahboom.com)    第6周   （1次）国庆后

---------------------------

3周-完成平台、环境的准备，以及任务规划。

1-2周准备工作
