# Linux 命令与调试笔记（grep/awk/sed、权限、软硬链接、ps/top、strace、gdb）

> 环境：Ubuntu 22.04，全程终端 + gcc + gdb，不用 IDE。
> 面向：嵌入式 / Linux 系统编程 / 11408 面试高频考点。

## 一、文本三剑客：grep / awk / sed

### grep：按内容过滤行

```bash
grep "hello" test.txt        # 找含 hello 的行
grep -n "hello" test.txt     # -n 显示行号
grep -r "key" ./             # -r 递归搜索目录
grep -i "hello" test.txt     # -i 忽略大小写
grep -v "comment" test.txt   # -v 反向匹配（排除）
ps aux | grep app            # 管道配合，过滤进程
```

### awk：按列处理、统计

awk 默认空格分隔：`$0` 整行，`$1` 第 1 列，`$2` 第 2 列。

```bash
awk '{print $2,$4}' test.txt        # 打印第 2、4 列
awk '$1>10 {print $0}' test.txt     # 第 1 列大于 10 才打印
awk -F: '{print $1}' /etc/passwd    # -F 指定分隔符
awk '{sum+=$1} END {print sum}' test.txt   # END 最后执行一次，求和
```

### sed：流编辑器，替换 / 删除 / 截取行

```bash
sed 's/abc/123/g' test.txt      # 替换（g 全局），只输出不改文件
sed -i 's/abc/123/g' test.txt   # -i 真正修改原文件
sed '3d' test.txt               # d = delete，删掉第 3 行（不改原文件）
sed -n '2,5p' test.txt          # -n 关闭默认输出 + p 打印 → 只显示 2~5 行
```

关键区分：

- `d` = delete，删除当前行；不加 `-i` 原文件不变。
- `-n` = 静默模式，关掉 sed 每行自动输出；必须配合 `p` 才有意义。
- 对比：`sed '2,5p'`（不加 -n）会让 2~5 行重复输出两遍。

一句话：**grep 找行，awk 取列计算，sed 改文本。**

## 二、文件权限

权限位：`r(4) w(2) x(1)`，分三组：所有者 u、同组 g、其他 o。

```bash
chmod 755 test.sh          # u:rwx  g:r-x  o:r-x
chmod +x test.sh           # 给所有人加执行权限
chown jiang test.txt       # 改所有者
chown jiang:jiang test.txt # 所有者 + 所属组
```

高频考点：

- 目录的 `x` 权限表示**能否进入该目录**，没有 x 就连里面的文件名都读不到。
- 文件的 `w` 权限只控制文件内容能否被修改；**能不能删除一个文件，取决于它所在上级目录的 w 权限**，与文件自身权限无关。

## 三、软链接与硬链接（ln）

```bash
ln src.txt hardlink      # 硬链接
ln -s src.txt softlink   # 软链接（符号链接，类似 Windows 快捷方式）
ls -i                    # 查看 inode 号，区分两者
```

| 对比项 | 硬链接 | 软链接 |
| --- | --- | --- |
| inode | 与原文件同一个 inode | 独立 inode，内容为目标路径 |
| 跨文件系统 | 不可以 | 可以 |
| 链接目录 | 不可以 | 可以 |
| 删除原文件 | 数据仍在（链接数减 1） | 变成坏链接（失效） |

## 四、进程查看：ps / top / htop

```bash
ps aux                # 所有进程（常用）
ps -ef                # 另一种格式，含 PPID 父进程号
ps aux | grep gdb     # 过滤
top                   # 实时监控，P 按 CPU 排序、M 按内存排序、q 退出
htop                  # 增强版 top（需 apt install htop）
pgrep test            # 只取 PID
kill PID              # SIGTERM 正常终止
kill -9 PID           # SIGKILL 强制杀死
```

概念考点：僵尸进程（子进程退出、父进程未 wait，状态 Z）、孤儿进程（父进程先退出，被 init/systemd 收养）。

## 五、strace：跟踪系统调用

```bash
strace ./app                 # 跟踪所有系统调用
strace -e open ./app         # 只看 open
strace -p 1234               # 附着到运行中的进程
strace -o log.txt ./app      # 输出到文件
```

定位思路：程序莫名卡住、打不开文件、权限报错、socket 连不上，用 strace 直接看是哪一条系统调用返回了错误。
一句话区分：**gdb 看源码逻辑崩溃，strace 看程序卡在哪个系统调用。**

## 六、gdb 定位段错误 SIGSEGV（最高频）

编译必须带调试信息、关闭优化：

```bash
gcc -g -Wall -O0 seg.c -o seg
gdb ./seg
```

gdb 内常用命令：

```gdb
run              # 运行，直到崩溃
bt               # backtrace，打印调用栈（核心）
l                # list，看附近源码
info locals      # 查看当前栈帧局部变量
p p              # 打印变量/指针的值
p *p             # 解引用查看
frame 0          # 切到第 0 层栈帧
quit             # 退出
```

标准排查流程：

1. `gcc -g -Wall -O0` 编译；
2. `gdb ./seg` 后 `run` 复现崩溃，gdb 会提示 `SIGSEGV` 并指出出错行；
3. `bt` 看调用栈，定位崩溃函数与行号；
4. `info locals` / `p 变量` 检查指针是否为 NULL、是否越界；
5. 线上环境开 core dump，事后离线分析。

段错误常见 4 个原因：

1. 空指针解引用：`int *p = NULL; *p = 100;`
2. 数组越界访问；
3. 野指针（`free` 之后继续使用）；
4. 修改只读内存（如字符串字面量 `char *s = "aaa"; s[0] = 'x';`）。

### core dump 离线调试

```bash
ulimit -c unlimited      # 临时放开 core 文件大小限制
# 崩溃后生成 core.xxx，然后：
gdb ./app core.xxx
bt
```

## 七、配套练习

1. 写一个触发段错误的程序，用 gdb + bt 定位（必练，见本目录 `seg.c`）。
2. 写 fork 父子进程，用 ps/htop 观察两个 PID，再制造僵尸进程。
3. open 一个权限不足的文件，用 strace 观察返回值。
4. 软硬链接对比实验，`ls -i` 看 inode 差异。
5. `sed -n '2,5p'` 与 `sed '2,5p'` 输出对比，理解 `-n` 的作用。

## 八、面试简答题（附答案）

### 1. grep、awk、sed 的作用与区别？

grep 按内容筛选行；awk 按列分割、提取、做数值统计；sed 是流编辑器，对文本做替换、删除、截取行等修改操作。口诀：grep 找行，awk 取列计算，sed 改文本。

### 2. 硬链接与软链接的区别？

硬链接与原文件共用同一个 inode，不能跨文件系统、不能链接目录，删除其中一个只要还有其他链接存在数据就不丢；软链接有独立 inode，内容为目标路径，可跨分区、可链接目录，原文件删除后软链接失效。用 `ls -i` 查看 inode。

### 3. 目录的 x 权限是什么含义？文件有 w 权限就能删除它吗？

目录的 x 权限表示能否进入、访问该目录内部，没有 x 即使有 r 也无法读取目录内容。文件的 w 权限只表示内容可修改；删除文件由**该文件所在上级目录的 w 权限**决定，与文件自身权限无关。

### 4. strace 与 gdb 的适用场景差异？

gdb 是源码级调试器，用于断点调试、单步执行、查看变量，适合定位段错误这类代码层面的崩溃；strace 跟踪进程的系统调用，适合排查程序卡在内核交互环节的问题，如打不开文件、read 阻塞、mmap 失败。

### 5. 如何用 gdb 定位段错误？段错误的常见原因有哪些？

流程：用 `gcc -g -Wall -O0` 编译带调试信息并关闭优化；`gdb ./程序`；`run` 复现崩溃；`bt` 打印调用栈定位崩溃函数与行号；配合 `info locals`、`p 变量` 检查指针与变量。线上可 `ulimit -c unlimited` 生成 core 文件离线调试。

常见原因：① 空指针解引用；② 数组越界；③ 野指针（free 后继续使用）；④ 修改只读字符串常量。
