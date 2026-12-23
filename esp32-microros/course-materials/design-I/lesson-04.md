# 第4次课-下载资料，尝试使用小车-课后版

[返回课程目录](README.md) · 综合设计 I 课堂讲义正文（公开节选）

> 原文中的图示、附件和个人配置已省略。课堂示例与本项目的测试结果请分开阅读。

参考资料：

轮式小车底盘  https://www.yahboom.com/study/wheeled\_chassis

MicroROS机器人控制板  https://www.yahboom.com/study/MicroROS-Board

MicroROS Robot    https://www.yahboom.com/study/MicroROS-ESP32

【这些资料，从何入手？】

针对综合设计I，有哪些问题需要解决？  （讨论）

（1）★★★组装小车

（2）两驱电机连接控制板4个电机接口的任意两个？--\> 代码如何知道我用的是哪两个电机接口，哪个是左电机，哪个是右电机？

（3）电机参数？轮子参数？

（4）控制板的MCU（单片机）esp32，要了解掌握吗？掌握多少？

（5）控制板出厂时，有开箱可用的例程，让小车动起来？如果有，有源代码工程？或者说出厂有没有开销即用的例程？

（6）★★★esp32的开发环境？编辑、编译、调试环境？执行程序下载的软件和硬件连接？

（7）★★ROS2与MicroROS的关系?

（8）★控制板出厂有MicroROS的固件，可以其哪些作用？  或

（9）★直接基于ROS2进行小车控制的开发？是否要学习掌握ROS2的基础？

（10）小车的运动控制理论，从原理上如何实现直线、转弯的控制，包括运动距离的准确控制，转弯的准确控制？

（11）★在ROS下，上面的运动控制是否大大简化？或者说是否提供了库实现控制？

（12）在保证正常完成赛道的基础上，如何提高速度？如何实现多圈重复？

MicroROS Robot    https://www.yahboom.com/study/MicroROS-ESP32

开箱测评视频：与我们平台类似的完整小车！

从microROS-robot小车入手！

\< microROS-esp32-robot产品说明书.pdf\>

\<microROS-esp32-robot使用前必看-学习路线.pdf\>

\< microROS-esp32-robot快速上手（必看）.pdf\>

资料下载位置： 整个大约56GB

虚拟机镜像下载：

在资料包中，如下图：

   虚拟机工具vmware，参考：开发前准备-\>虚拟机安装与启动

利用预置代码，控制小车运动！ 虚拟机快速启动键盘遥控

1、虚拟机快速启动键盘遥控 (yahboom.com)

\< microROS-esp32-robot虚拟机快速启动键盘遥控.pdf \>

然后，根据下边说明，按下相对应的按键，即可控制小车运动，

【i】：往前走 【,】：往后退

【l】：右自转 【j】：左自转

【u】：左转 【o】：右转

【m】：左后倒车 【.】：右后到车

搭建ESP32-IDF开发环境（默认虚拟机镜像已经安装IDF）

    开发环境搭建 --\>  2、搭建ESP32-IDF开发环境 (yahboom.com)

ESP32开发环境支持Windows、Linux和Mac平台。

在Linux和Mac平台需要从源码下载并安装ESP-IDF开发环境。

在Windows平台有多种开发环境可选，有官方的ESP-IDF环境，有使用arduino IDE软件开发环境，有使用VS Code+PlatformIO IDE开发方式等。

这里以Ubuntu系统从源码下载并安装ESP-IDF开发环境的方式为例。默认系统已经安装IDF

注意：每次打开新终端都需要先激活ESP-IDF开发环境才可以编译ESP-IDF的工程。

         source ~/esp/esp-idf/export.sh

测试编译hello\_world程序生成固件。

    cd ~/esp/esp-idf

    cd examples/get-started/hello_world

    idf.py set-target esp32s3

    idf.py build

查看生成的固件

    ls build/*.bin

    ls build/bootloader/*.bin

    ls build/partition_table/*.bin
