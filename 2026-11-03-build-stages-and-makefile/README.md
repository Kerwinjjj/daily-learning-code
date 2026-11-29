# 2026-11-03 · 编译链接四个阶段与手写 Makefile

## 四个阶段

```
demo_main.c ──预处理──> .i ──编译──> .s ──汇编──> .o ──链接──> app.exe
              (gcc -E)      (gcc -S)     (as)      (ld)
```

| 阶段 | 干什么 | 命令 |
|---|---|---|
| 预处理 | `#include` 展开、`#define` 替换、删注释 | `gcc -E a.c -o a.i` |
| 编译 | C → 汇编（语法/类型检查在这） | `gcc -S a.i -o a.s` |
| 汇编 | 汇编 → 可重定位目标文件 | `gcc -c a.s -o a.o` |
| 链接 | 多个 `.o` + 库 → 可执行，填地址 | `gcc a.o b.o -o app` |

实测：一个 14 行的 `.c` 展开成 `main.i` 后 **1516 行 / 114116 字节**，`#include/#define` 残留 0 条。

## 链接的核心：符号表

`nm demo_main.o`：

```
U __main      ← 本文件用了但没定义
U frame_pack  ← 只有声明
T main        ← 本文件定义的函数
U printf
```

`nm demo_uart_frame.o`：`T frame_pack`、`T frame_checksum`、`T frame_parse`。

`objdump -r demo_main.o` 能看到重定位表。链接时找不到定义，报错会把偏移原样带出来：

```
demo_main.c:(.text+0x26): undefined reference to `frame_pack'
```

## 两种链接错误

| 错误 | 含义 | 修法 |
|---|---|---|
| `undefined reference to 'x'` | 声明了，没人定义 | 补上实现所在的目标文件 |
| `multiple definition of 'x'` | 两个 `.o` 都定义了 | 只留一份；头文件只放声明 |

所以**头文件里绝不能定义变量**（`int g;`），只能 `extern int g;`。

## Makefile 最小三条规则

```make
app: demo_main.o demo_uart_frame.o
	gcc $^ -o app

%.o: %.c
	gcc -c $< -o $@
```

格式死规则：**目标: 依赖**，下一行必须 **Tab** 缩进。空格会报 `missing separator`。

## 本目录 Makefile 的两个坑

**坑 1：行尾注释污染变量值**

```make
CC := gcc   # 编译器     ← CC 的值变成 "gcc" + 一串空格
```

Windows 下更坑：Linux 分支 `EXE :=` 直接变成一串空格，产生一个叫 `"   "` 的目标。**注释一律写在上一行。**

**坑 2：Windows 产物带 `.exe`**

`size $@` 找不到 `app`。解法是平台分支：

```make
ifeq ($(OS),Windows_NT)
  EXE  := .exe
  RM_F := del /Q /F
else
  EXE  :=
  RM_F := rm -f
endif
```

## `-MMD -MP` 必须开

改 `uart_frame.h` 里的常量后：

| 配置 | 结果 |
|---|---|
| 有 `-MMD` | `demo_main.c` 与 `demo_uart_frame.c` 两个都重编 ✅ |
| 关掉 | `Nothing to be done for 'all'.`，二进制里还是旧值 ❌ **过期二进制** |

`.d` 内容：`demo_main.o: demo_main.c uart_frame.h`，第二行 `uart_frame.h:` 是 `-MP` 加的假目标，防止头文件被删后报错。

## 增量编译的判据是时间戳

依赖比目标新 → 重跑；否则 `'app.exe' is up to date.`
实测坑：`.o` 与 `app.exe` 落在**同一秒**时 make 判定不需更新，输出 `Nothing to be done`；隔 2 秒才正常。

## 构建产物大小

```
text 15948   data 212   bss 416
```

嵌入式盯这三个数：`text` 进 Flash，`data` 占 Flash + 启动拷到 RAM，`bss` 占 RAM。

## 口述题

- 为什么必须把 `.c` 分成 `.o` 再链接？→ 编译单文件时看不到别的翻译单元，地址只能留空等链接填。
- `$@ $< $^` 各是什么？→ 目标、第一个依赖、所有依赖。
- 为什么要 `.PHONY`？→ 防止同名文件存在时 `make clean` 不执行。
