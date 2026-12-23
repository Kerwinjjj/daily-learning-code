# 第19次课-microROS的速度订阅话题以及发布话题

[返回课程目录](README.md) · 综合设计 I 课堂讲义正文（公开节选）

> 原文中的图示、附件和个人配置已省略。课堂示例与本项目的测试结果请分开阅读。

MicroROS Robot (yahboom.com)

MicroROS基础例程：

1、发布话题 (yahboom.com)

2、订阅话题 (yahboom.com)

6、订阅速度控制话题 (yahboom.com)

学习ESP32-microROS组件，接入ROS2环境，订阅控制小车速度的话题。即，在虚拟机ROS2中，发布速度控制话题，而小车（esp32控制板）订阅这个速度话题，从而实现在虚拟机下控制小车运动！代码例程位于：

~/esp/Samples/microros\_samples/twist\_subscriber

该例程电机驱动、PID速度控制、310编码器读取等完全继承前面的car\_motion例程。所以需要把编码器电机的相关组件复制到项目的components目录下。（例程已经复制）

参考前面话题订阅、发布，还是在main/main.c中有如下定义：要连接的WiFi名称和密码。

    #define ESP_WIFI_SSID      CONFIG_ESP_WIFI_SSID

    #define ESP_WIFI_PASS      CONFIG_ESP_WIFI_PASSWORD

    #define ESP_MAXIMUM_RETRY  CONFIG_ESP_MAXIMUM_RETRY

以及ROS\_NAMESPACE、ROS\_DOMAIN\_ID、ROS\_AGENT\_IP和ROS\_AGENT\_PORT。

    #define ROS_NAMESPACE      CONFIG_MICRO_ROS_NAMESPACE

    #define ROS_DOMAIN_ID      CONFIG_MICRO_ROS_DOMAIN_ID

    #define ROS_AGENT_IP       CONFIG_MICRO_ROS_AGENT_IP

    #define ROS_AGENT_PORT     CONFIG_MICRO_ROS_AGENT_PORT

而代码中的CONFIG\_ESP\_XXX, CONFIG\_MICRO\_ROS\_XXX其实是在sdkconfig文件中定义。所以例程代码的使用IDF工具编译前，需要通过打开ESP-IDF的配置工具（命令：idf.py menuconfig），打开micro-ROS Settings，在micro-ROS Agent IP填入代理主机的IP地址，在micro-ROS Agent Port填入代理主机的端口号；打开micro-ROS Settings-\>WiFi Configuration，在WiFi SSID和WiFi Password这两栏填入自家的WiFi名称和密码。

【记得先激活ESP-IDF开发环境：source ~/esp/esp-idf/export.sh】

注意：idf.py menuconfig命令需要虚拟机连接上网！

烧写esp32后，开机，ESP32尝试连接WiFi热点，再尝试连接代理IP和端口。注意请先将小车架空，避免小车在桌面乱动。请输入以下命令开启代理：

    docker run -it --rm -v /dev:/dev -v /dev/shm:/dev/shm --privileged --net=host microros/micro-ros-agent:humble udp4 --port 8090 -v4

   ESP32连接成功后创建一个节点和一个订阅者。

   此时可以在虚拟机另开一个终端，查看/twist\_subscriber节点。

    ros2 node list

    ros2 node info /twist_subscriber

    在虚拟机中向/cmd\_vel话题发布数据，控制机器人小车以0.5m/s向前行走。

    ros2 topic pub --once /cmd_vel geometry_msgs/msg/Twist "{linear: {x: 0.5, y: 0.0, z: 0.0}, angular: {x: 0.0, y: 0.0, z: 0.0}}"

向/cmd\_vel话题发布数据，控制机器人小车以1.5rad/s旋转。

    ros2 topic pub --once /cmd_vel geometry_msgs/msg/Twist "{linear: {x: 0.0, y: 0.0, z: 0.0}, angular: {x: 0.0, y: 0.0, z: 1.5}}"

向/cmd\_vel话题发布数据，控制机器人小车停止。

    ros2 topic pub --once /cmd_vel geometry_msgs/msg/Twist "{linear: {x: 0.0, y: 0.0, z: 0.0}, angular: {x: 0.0, y: 0.0, z: 0.0}}"

    在串口模拟器上可以看到打印出来的信息，表示订阅成功。

【可以尝试连续发布直线，转弯，回到起点的测试命令？】

7、发布速度话题 (yahboom.com)

学习ESP32-microROS组件，接入ROS2环境，发布机器人小车的odom速度话题。即esp32向虚拟机发布速度话题！例程代码位置：

    cd ~/esp/Samples/microros_samples/odom_publisher

例程编译、烧写、运行参考前面。连接代理后成功后创建一个节点、一个发布者和一个订阅者。此时可以在虚拟机另开一个终端，查看/odom\_publisher节点。

    ros2 node list

    ros2 node info /odom_publisher

向/cmd\_vel话题发布数据，控制机器人小车以0.5m/s向前行走。

    ros2 topic pub --once /cmd_vel geometry_msgs/msg/Twist "{linear: {x: 0.5, y: 0.0, z: 0.0}, angular: {x: 0.0, y: 0.0, z: 0.0}}"

订阅/odom\_raw话题的数据，按Ctrl+C结束命令

    ros2 topic echo /odom_raw

查看/odom\_raw话题的频率，大约为20hz则为正常。按Ctrl+C结束命令

    ros2 topic hz /odom_raw

向/cmd\_vel话题发布数据，控制机器人小车停止。

    ros2 topic pub --once /cmd_vel geometry_msgs/msg/Twist "{linear: {x: 0.0, y: 0.0, z: 0.0}, angular: {x: 0.0, y: 0.0, z: 0.0}}"
