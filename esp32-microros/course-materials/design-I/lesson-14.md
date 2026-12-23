# 第14次课-开始ROS

[返回课程目录](README.md) · 综合设计 I 课堂讲义正文（公开节选）

> 原文中的图示、附件和个人配置已省略。课堂示例与本项目的测试结果请分开阅读。

前面基本完成esp32控制板实现小车的指定轨迹运动。

ROS-机器人操作系统引入，（1）什么是ROS？（2）为啥要引入ROS？（3）MicroROS又是什么？

\<ROS在智能小车运动控制中的应用-LLM讨论.docx\>

问：使用机器人操作系统ROS会带来什么好处呢？如果以智能小车运动控制（前进、后退、转弯）为例，请给出运行ROS的主控与运动控制板（该控制板通过驱动电机连接车轮）直接的关系。如果能画一个图来说明，就更好。

\<智能小车ROS主控与运动控制板关系解析.pdf \>

问：以智能小车为例，ROS主控与运动控制板的关系通常分为两层：（1）. ROS主控 (上位机)： 通常是一台计算能力较强的计算机（如NVIDIA Jetson, Intel NUC，甚至是一台笔记本电脑）。它负责运行ROS核心（Master）、处理高级算法（如感知、决策、规划）、提供人机交互等“大脑”级任务。（2）运动控制板 (下位机)： 通常是一个微控制器（如STM32, Arduino, ESP32）。它负责执行具体的、实时性要求高的“肌肉”级任务：接收主控发来的速度指令，通过电机驱动板（如TB6612, L298N）控制电机转速和方向，并可能返回一些底层数据（如编码器计数）。所以，在这个结构下，下位机的运动控制板，如ESP32,应该只需要接收和处理上位机的话题就可以，好像不需要复杂的操作系统啊。现在ROS官方发布了用于MCU的microROS，在上面这种智能小车的运动控制中，为何还要用microROS？

解决是上面的问题后，（4）我用ROS、MicroROS做什么？（5）我如何学习、掌握，以便解决第4问题？

\< ESP32与ROS2小车自动行驶实现指南-deepseek.pdf\>

问：我现在用esp32控制板做了一个2轮差速电机驱动，然后我打算使用ROS2完成小车的控制，实现固定道路（有直道、弯道，且道路参数已知）的自动行驶。esp32控制板有microROS支持，所以，我该如果学习、掌握ROS，并实现目标？

继续问：嗯，我也是第1次接触ROS2以及microROS，所以这个方面需要你提供帮助，以便我快速掌握。

【第5次课的计划，回顾】

--------------------------------------

10周MicroROS ，

1、发布话题 (yahboom.com)

2、订阅话题 (yahboom.com)

6、订阅速度控制话题 (yahboom.com)

7、发布速度话题 (yahboom.com)

10、自定义传输方式 (yahboom.com)

------------------------------

8-9周： ROS2 （9周安排1次中期交流）

1、ROS2简介 (yahboom.com)         第7周 （2次）   比原定计划推迟1周！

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

MicroROS Robot (yahboom.com)

有关于ROS2的相关资料，包括视频，很好的参考！

\<ROS2基础教程\>：1-6：简介、安装、vscode环境、工作空间、功能包、节点

ROS2思考几个问题： 工作空间、功能包、节点、编译工具、编辑工具、“ROS2集成开发环境搭建”部分中的vscode开发环境的作用？（编辑？编译？调试？）

先建立一个工作空间（即project项目工程文件夹，参考“4、ROS2工作空间”）

src目录要自己创建，而其它目录可以使用colcon build命令创建

在src目录下创建一个功能包

        ros2 pkg create pkg_helloworld_cpp --build-type ament_cmake --dependencies rclcpp --node-name helloworld

上面这个命令，已经有节点了。

在工作空间目录（src上级），编译功能包（参考“5、ROS2功能包”）

添加一个节点，如helloworld, 通常应该在创建功能包时同时创建节点。相同功能包应该可以创建不同节点（python版helloworld、c++版helloworld）？ 待验证！

（参考“6、ROS2节点”，自动生成python节点框架，然后修改、编译、运行）

添加一个节点，C++版的helloworld，编译、运行？
