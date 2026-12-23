# ESP32-S3 两轮差速小车 · micro-ROS 实验记录

2026-12-22 至 12-23｜Ubuntu 22.04 + ROS 2 Humble + ESP-IDF 5.1 系列

**当前进度**　ESP32 已连接 Agent，单次零速度指令触发回调，506 ms 后记录了超时制动请求。后一次 0.1 m/s 指令只看到电脑端发布记录，串口截图没有对应回调。随后发现两个同名订阅节点，原因待查。尚未确认实际行驶与制动效果。

本目录根据课堂实验中贴出的源码和终端记录整理。依赖亚博虚拟机自带的 twist_subscriber 示例和电机组件。整理版做了变量简化，没有从虚拟机逐字导出工程，也没有包含课件、固件镜像、热点凭据或本机地址。

## 实验过程

1. 用 talker、listener 验证话题通信，用 yahboom_keyboard 发布 Twist 并监听 /cmd_vel。
2. [串口版本查询](tools/check_robot.py) 连续三次得到 None，收到与请求相同的数据。复位时看到 UART0、UART1 接收任务，推测为串口回显示例。将检测脚本放在亚博 config_robot.py 同目录，用 python3 check_robot.py 运行。只查询亚博配置协议，不能用它判断自编译 micro-ROS 节点是否正常。
3. VMware 从 NAT 切到桥接，Ubuntu 重启 NetworkManager 后取得热点网段的 IPv4 地址。ESP32 使用 WLAN，Agent 使用 UDP 8090，Domain ID 为 20，命名空间留空。
4. 将四路轮速计算改为左轮 M1、右轮 M3。保留四通道驱动，M2、M4 目标置零。轮距暂取 135 mm，轮周 150.8 mm，1040 计数/圈。FreeRTOS 为 1000 Hz，电机任务每 10 tick 运行一次。几何参数仍需实测。
5. 虚拟机中修改后的工程编译、烧录成功。加入超时检测后以零速消息验证了软件分支。

## 复现实验

先备份原工程。将 [car_motion.c](firmware/car_motion.c) 放入原工程 components/car_motion/，在同目录 car_motion.h 中设置以下宏。左右轮目标速度分别为 v − ωL/2 和 v + ωL/2，反馈只取 M1 和 M3。

```c
#define ROBOT_WIDTH (0.135f)
#define ROBOT_APB (ROBOT_WIDTH / 2.0f)
```

按[通信超时处理](firmware/watchdog.md)修改 main/main.c。驱动轮悬空，准备随时断电。终端一加载工具链，配置并构建工程。

```bash
cd ~/esp/Samples/microros_samples/twist_subscriber
source ~/esp/esp-idf/export.sh
ip -br addr
idf.py menuconfig
idf.py build
```

在 micro-ROS Settings 中填热点参数和虚拟机当前 IPv4 地址，端口 8090。在 example-app settings 核对域和命名空间。确认目标为 ESP32-S3，并核对板子串口后再写入固件。烧录会覆盖现有程序。

```bash
idf.py -p /dev/ttyUSB0 flash monitor
```

终端二用 docker ps 查看代理，仅在没有对应容器时启动课程虚拟机内的脚本。先核对脚本内容，它使用主机网络及特权容器。

```bash
docker ps
# 确认没有运行中的代理后再执行
sh ~/start_agent_computer.sh
```

终端三确认订阅者，再单发一条零速度消息。串口应出现 cmd_vel 和超时日志。

```bash
ros2 node list
ros2 topic info /cmd_vel --verbose
ros2 topic pub --once /cmd_vel geometry_msgs/msg/Twist "{}"
```

## 排错与下次实验

| 现象 | 处理 |
| --- | --- |
| idf.py 找不到 | 每个新终端重新 source 工具链 |
| 烧录时串口无数据 | 用 sudo fuser -v /dev/ttyUSB0 查占用，旧监视器用 Ctrl+] 退出 |
| UDP 8090 报 errno 98 | 检查已有 Agent，避免重复启动 |
| 同名节点出现两次 | 对比订阅端点 GID，检查 Agent 会话和开发板复位记录。只保留一个实验代理，重新连接后用零速度复测 |

下一次先验证连续零速度消息能稳定到达，停止发布后再次确认超时日志。随后架空低速验证左右轮方向、编码器符号和实际制动，再做地面距离与转角标定。

## 本机测试

在本目录运行，使用 tests/car_motion.h 模拟硬件。测试覆盖 6 组正逆解和未接通道干扰，不验证真实 PWM、网络或制动。

```bash
gcc -std=c11 -Wall -Wextra -Werror -Itests tests/test_motion.c firmware/car_motion.c -o test_motion
./test_motion
```
