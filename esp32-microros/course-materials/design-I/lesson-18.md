# 第18次课-MicroROS-第10周

[返回课程目录](README.md) · 综合设计 I 课堂讲义正文（公开节选）

> 原文中的图示、附件和个人配置已省略。课堂示例与本项目的测试结果请分开阅读。

走进microROS，拯救单片机！微控制器也能轻松实现ROS2机器人应用！\_哔哩哔哩\_bilibili

MicroROS与ROS2的关系‌

MicroROS是ROS2的嵌入式版本，专为资源受限的微控制器设计，通过轻量级协议（如DDS-XRCE）实现与标准ROS2的兼容。它保留了ROS2的核心架构（节点、话题、服务），但删除了非必要功能以降低内存占用，使开发者能在Arduino、STM32等设备上运行ROS2应用。两者共享代码库和工具链，但MicroROS通过代理机制与ROS2主系统协同，形成“边缘计算+云端控制”的分层体系。

‌MicroROS与ROS2的代理机制‌

代理是MicroROS与ROS2通信的关键桥梁，承担协议转换和网络集成的核心功能。它将微控制器端的轻量级DDS-XRCE协议转换为标准ROS2的DDS/RTPS协议，支持串口、蓝牙、Wi-Fi等多种通信方式。通过代理，微控制器节点可调用ROS2的服务、动作等高级功能，而ROS2主系统无需感知底层设备的资源限制。这一设计解决了嵌入式设备与标准ROS2的兼容性问题，广泛应用于工业机器人、智能硬件等场景。

MicroROS与ROS2的关系：

\<15.microROS控制板开发环境搭建\>

---\>  4.安装ESP32-microros组件: 为esp32板子上的代码开发提供静态连接库!

参考链接: 4、安装ESP32-microros组件 (yahboom.com)

      ---\>  5.安装和启动microros代理: 虚拟机启动microros代理:docker方式, 自己编译源代码后运行(基于ROS2)

        参考链接: 5、安装和启动microros代理 (yahboom.com)

MicroROS Robot (yahboom.com)

MicroROS基础例程：

1、发布话题 (yahboom.com)

学习ESP32-microROS组件，接入ROS2环境，发布int32话题。main/main.c中有如下定义：要连接的WiFi名称和密码。

    #define ESP_WIFI_SSID      CONFIG_ESP_WIFI_SSID

    #define ESP_WIFI_PASS      CONFIG_ESP_WIFI_PASSWORD

    #define ESP_MAXIMUM_RETRY  CONFIG_ESP_MAXIMUM_RETRY

以及ROS\_NAMESPACE、ROS\_DOMAIN\_ID、ROS\_AGENT\_IP和ROS\_AGENT\_PORT。

    #define ROS_NAMESPACE      CONFIG_MICRO_ROS_NAMESPACE

    #define ROS_DOMAIN_ID      CONFIG_MICRO_ROS_DOMAIN_ID

    #define ROS_AGENT_IP       CONFIG_MICRO_ROS_AGENT_IP

    #define ROS_AGENT_PORT     CONFIG_MICRO_ROS_AGENT_PORT

而代码中的CONFIG\_ESP\_XXX, CONFIG\_MICRO\_ROS\_XXX其实是在sdkconfig文件中定义。所以例程代码的使用IDF工具编译前，需要通过打开ESP-IDF的配置工具（命令：idf.py menuconfig），打开micro-ROS Settings，在micro-ROS Agent IP填入代理主机的IP地址，在micro-ROS Agent Port填入代理主机的端口号；打开micro-ROS Settings-\>WiFi Configuration，在WiFi SSID和WiFi Password这两栏填入自家的WiFi名称和密码。

注意：idf.py menuconfig命令需要虚拟机连接上网！

    这个例程的位置：~/esp/Samples/microros\_samples/publisher

    记得激活IDF工具：source ~/esp/esp-idf/export.sh

配置完成后，编译、烧写esp32后，开机，ESP32尝试连接WiFi热点，再尝试连接代理IP和端口。

    请输入以下命令开启代理：

    docker run -it --rm -v /dev:/dev -v /dev/shm:/dev/shm --privileged --net=host microros/micro-ros-agent:humble udp4 --port 8090 -v4

   ESP32连接成功后创建一个节点和一个发布者，发布频率为10hz，数字递增。

   此时可以在虚拟机另开一个终端，查看/esp32\_publisher节点。

    ros2 node list

    ros2 node info /esp32_publisher

   虚拟机下也可以订阅/publisher话题的数据（来自ESP32板子）。按Ctrl+C结束命令。

    ros2 topic echo /publisher

   查看/publisher话题的频率，大约为10hz则为正常。按Ctrl+C结束命令

          ros2 topic hz /publisher

2、订阅话题 (yahboom.com)

学习ESP32-microROS组件，接入ROS2环境，订阅int32话题。

编译、烧写、运行参考前面发布话题。

连接成功后创建一个节点和一个订阅者。

可以在虚拟机另开一个终端，查看/esp32\_publisher节点。

        ros2 node list

    ros2 node info /esp32_subscriber

向/subscriber话题发布int数据为123的信息。按Ctrl+C结束命令。

    ros2 topic pub /subscriber std_msgs/msg/Int32 "data: 123"

在串口模拟器上可以看到打印出来的信息为123，表示订阅成功。

【可以尝试同时运行esp32\_subscriber，esp32\_publisher，实现esp32板子上的microROS订阅自己发布的话题？】
