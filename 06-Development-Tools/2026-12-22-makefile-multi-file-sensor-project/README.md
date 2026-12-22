# 2026-12-22 · 多文件 C 工程与 Makefile 实验

## 实验目标
练习把一个简单 C 项目拆分为主程序、头文件和功能实现文件，并使用 Makefile 自动编译和链接。

## 项目结构
```
sensor_project/
├── main.c
├── sensor.c
├── sensor.h
└── Makefile
```

## 文件职责
- `main.c`：主程序，调用传感器初始化和读取函数。
- `sensor.h`：声明传感器函数，并使用 include guard 防止重复包含。
- `sensor.c`：实现传感器函数；用静态变量模拟传感器读数。
- `Makefile`：定义编译器、编译选项、目标文件、链接规则和清理规则。

## 编译与运行
```bash
make
./app
make clean
```

预期运行输出：
```text
Sensor Init OK!
Sensor Value: 22
```

## Makefile 重点
- `all` 是默认目标，执行 `make` 时生成 `app`。
- `main.c`、`sensor.c` 分别编译为 `main.o)、`sensor.o`。
- 链接两个目标文件生成可执行文件 `app`。
- `$@` 表示当前规则的目标，`$^` 表示所有依赖，`$<` 表示第一个依赖。
- 命令行必须使用 Tab 缩进。
- `make clean` 删除目标文件和可执行文件，不删除源代码。

## 验证状态
用户在 Ubuntu 22.04 虚拟机中成功执行 `make`，截图确认 `main.o`、`sensor.o` 编译并链接生成 `app`，没有显示编译错误。运行 `./app` 和 `make clean` 尚待单独确认。

## 学习边界
这里的 sensor 数据是软件模拟值，不是从真实传感器硬件读取。