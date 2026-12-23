# 第7-8次课-从点灯开始学习esp32

[返回课程目录](README.md) · 综合设计 I 课堂讲义正文（公开节选）

> 原文中的图示、附件和个人配置已省略。课堂示例与本项目的测试结果请分开阅读。

开始第2阶段： esp32控制板基本使用

共5次课，从第7次，…，第11次课

持续时间第4、5、6周

核心任务：使用esp32控制板，实现小车的基本运动控制，通过编程控制，可完成固定道路的行驶。

分为三个阶段实现：

（1）esp32的代码编写、编译、运行。点LED灯、串口通讯两个例程。

（2）esp32的电机控制：驱动电机、读取电机编码器、PID控制电机速度共3个例程。

（3）小车运动学分析与理论：有1个例程，分析小车的运动学方程。在此基础上完成小车的固定道路行驶（含直道、转弯等）

第4周

1、点亮LED灯 (yahboom.com)

<https://www.yahboom.com/build.html?id=9275&cid=626>

4、串口通讯 (yahboom.com)

<https://www.yahboom.com/build.html?id=9278&cid=626>

重要提示：开始esp32的这些学习，需要将esp32出厂固件全部刷新。故第5次课的小车控制键盘例程再无法使用！

第4周目的：掌握esp32控制板的编程、编译、运行！了解后续阶段的例程！

实际情况：各组还在完成前面阶段的小车控制验证！有同学自行安装虚拟机系统，不建议。因为需要的相关依赖太多，应该先从默认的虚拟机镜像文件开始。毕竟大多数同学都是第1次接触虚拟机这个东东。

点灯LED：

（1）源代码理解：cd ~/esp/Samples/esp32\_samples/led/

main/main.c

components/led/led.c , led.h（2）编译：激活ESP-IDF开发环境（每次打开cmd窗口）, 实质上：配置环境变量！

           source ~/esp/esp-idf/export.sh

           idf.py build    （编译命令）   ---> 搭建ESP32-IDF开发环境部分

           idf.py set-target esp32s3     设置编译针对的目标板，是否必须？

     编译完成后，生成了哪些文件?

          build/\*.bin    main.bin

          build/bootloader/\*.bin

          build/partition\_table/\*.bin

 （3）烧写，即将编译后生成的bin（二进制文件写入到esp32芯片的flash中）

     【连接type C电缆和esp32控制板，选择连接到虚拟机】

          idf.py flash

  （4）打开串口模拟器  【可显示代码printf, ESP\_LOGI输出】

          idf.py monitor

   问题：esp32上的代码何时开始运行？ 打开开关自动运行？

（5）typeC电缆连接到主机，可以使用超级终端软件来显示esp32上的代码的printf, ESP\_LOGI输出。参考4、串口通讯 (yahboom.com)。例如：tera term

   问题：\<待解决\>

 （1）在\<烧录出厂固件\>文档中，使用flash\_download\_tool软件烧录出厂默认固件。

 （2）在\<esp-flash-tool烧录固件\>文档中，也使用flash\_download\_tool软件烧录编译好的程序，如main.bin、bootloader.bin、partition-table.bin。

 （3）在\<点亮led灯\>例程中，使用的是idf.py flash命令完成的烧录。

  那上面的（2）、（3）有什么不同？
