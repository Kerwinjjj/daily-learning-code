# 2026-11-30 · 文件IO：open/read/write、阻塞与非阻塞、fcntl

## fd 的三层结构

```
进程 fd 表  ──> 系统打开文件表(file 项) ──> inode 表 ──> 磁盘
(每进程一张)    (偏移 offset + O_NONBLOCK 等)   (真正文件)
```

- 0/1/2 固定是 stdin/stdout/stderr，`open` 返回**最小可用空位**。
- `fork` / `dup` 共享同一个 file 项，所以**偏移和非阻塞标志共享**；`FD_CLOEXEC` 是每个 fd 私有。

## open

```c
int fd = open("a.txt", O_RDONLY);
int fd = open("a.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
int fd = open("a.txt", O_WRONLY | O_CREAT | O_APPEND, 0644);
int fd = open("a.txt", O_RDWR | O_NONBLOCK);
int fd = open("lock", O_WRONLY | O_CREAT | O_EXCL, 0644);  // 原子创建，做锁文件
```

- 实际权限 = `mode & ~umask`（umask 通常 022，写 0666 落地是 0644）。
- `O_EXCL` 只有配上 `O_CREAT` 才有原子性。
- 成功的系统调用**不清 errno**，判断错误只看返回值 `< 0`。

## read / write 的返回值

| 返回值 | 含义 |
|---|---|
| `> 0` | 实际字节数，**可能小于 count（短读）** |
| `0` | EOF / 对端关闭 |
| `-1` | 出错：`EINTR` 重试，`EAGAIN` 非阻塞暂无数据 |

`write` 同理，可能只写一部分，**必须自己循环补齐**。

```c
while (1) {
    ssize_t n = read(fd_in, buf, sizeof(buf));
    if (n < 0) { if (errno == EINTR) continue; perror("read"); break; }
    if (n == 0) break;
    ssize_t written = 0;
    while (written < n) {
        ssize_t w = write(fd_out, buf + written, n - written);
        if (w < 0) { if (errno == EINTR) continue; perror("write"); return -1; }
        written += w;
    }
}
```

## 实测 1：文件拷贝

```bash
head -c 100000 /dev/urandom > src.bin
./copy src.bin dst.bin && cmp src.bin dst.bin
```

100000 字节完全一致。strace 对照：

```bash
strace -e trace=openat,read,write ./copy src.bin dst.bin
```

看三处：`openat` 返回的 fd（一般 3、4）、`read` 返回值是否等于请求长度、**最后一次 `read` 返回 0**（EOF，不是错误）。

## 阻塞 vs 非阻塞

| 模式 | 条件不满足时 |
|---|---|
| 阻塞（默认） | 进程睡在 S 态，让出 CPU，条件满足再唤醒 |
| `O_NONBLOCK` | 立即返回 `-1`，`errno = EAGAIN` |

```c
fcntl(fd, F_SETFL, flags | O_NONBLOCK);   // 必须 F_GETFL 先取再或
```

非阻塞必须配 `select/poll/epoll`，否则死循环空转，CPU 100%。

## fcntl 五类能力

| cmd | 作用 | 归属 |
|---|---|---|
| `F_DUPFD` | 复制 fd（可指定最小 fd 号） | — |
| `F_GETFD/F_SETFD` | `FD_CLOEXEC` | **每 fd 私有** |
| `F_GETFL/F_SETFL` | `O_NONBLOCK`/`O_APPEND`/`O_ASYNC` | **file 项共享** |
| `F_GETLK/F_SETLK(W)` | 文件区间记录锁 | — |
| `F_SETOWN/F_GETOWN` | 异步 IO 信号接收者 | — |

`F_SETFL` 不能改访问模式（O_RDONLY/WRONLY/RDWR 在 open 时定死），也不能加 `O_CREAT`/`O_TRUNC`。

## 实测 2：把 stdin 改成非阻塞

```bash
./nonblock_stdin < /dev/null
→ [0] read 返回 0（EOF）          # 6 次都是 0，注意不是 EAGAIN

(sleep 4; echo hi) | ./nonblock_stdin
→ [0] 无数据，read 返回 -1, errno=EAGAIN   # 这才是非阻塞

sleep 4 | ./你的程序        # 不设非阻塞
→ 进程卡死，2 秒后被 timeout 杀掉（退出码 124）
```

三种返回必须分清：`0` = EOF、`-1 EAGAIN` = 暂时没数据、`-1 EINTR` = 被信号打断。

坑：终端默认是 canonical 模式，敲字要回车才交给 `read`；要做到“按一个键立刻响应”，得用 `termios` 改成 raw 模式。

## 高频坑

1. 短读短写：返回值必须按“可能小于请求量”用，不循环就是 bug。
2. `lseek` + `write` 拼追加不安全，两个进程互相覆盖；用 `O_APPEND`，内核保证 seek+write 原子。
3. `printf`（stdio 缓冲）和 `write`（直接系统调用）混用会乱序。
4. `O_NONBLOCK` 配死循环 = CPU 100%。
5. `errno == EAGAIN || errno == EWOULDBLOCK` 两个都判最稳。
6. `close` 之后 fd 号会被下一次 `open` 复用，用错就写进别的文件。
7. `fopen/fread` 是库函数（有用户态缓冲），`open/read` 是系统调用；要 `select` 多路复用只能走系统调用这套。

## 口述题

- read 返回 0 和 -1 分别是什么？→ 0 是 EOF 不是错误；-1 看出 errno，EINTR 可重试，EAGAIN 是非阻塞暂无数据。
- 怎么把已开 fd 改成非阻塞？→ `F_GETFL` 取出原标志，再 `F_SETFL, flags | O_NONBLOCK`；直接 SET 会抹掉 O_APPEND。
- `F_GETFD` 和 `F_GETFL` 的区别？→ 前者管 fd 标志（FD_CLOEXEC），每 fd 私有；后者管文件状态标志，fork/dup 后共享。
- `O_APPEND` 与 `lseek` 到末尾再 write 的区别？→ 前者内核一次原子完成移动+写入，多进程并发不覆盖；后者两步会穿插。
- 为什么 write 也要循环？→ 可能短写，磁盘满/被信号打断/非阻塞缓冲满都会只写一部分。
