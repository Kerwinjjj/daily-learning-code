# Linux IPC、TCP/UDP 与 I/O 多路复用

这组代码对应最近学习的 Linux 系统编程内容，所有示例都带有中文注释。

## 文件说明

- `pipe_demo.c`：匿名管道，父子进程传递字符串。
- `fifo_demo.c`：FIFO 命名管道，演示独立文件路径形式的进程通信。
- `shared_memory_demo.c`：System V 共享内存，父子进程共享一块内存。
- `tcp_echo_server.c`：阻塞式 TCP Echo Server。
- `tcp_echo_client.c`：TCP Echo Client。
- `udp_echo_server.c`：UDP Echo Server。
- `udp_echo_client.c`：UDP Echo Client。
- `epoll_server.c`：非阻塞 socket + epoll ET 的多客户端 Echo Server。
- `Makefile`：统一编译和清理命令。

## 编译

```bash
make
```

## 运行

### TCP

终端一启动服务器：

```bash
./tcp_echo_server
```

终端二启动客户端：

```bash
./tcp_echo_client
```

### UDP

```bash
./udp_echo_server
./udp_echo_client
```

### epoll

```bash
./epoll_server
nc 127.0.0.1 8080
```

## 学习重点

- 管道和共享内存解决进程间数据交换问题。
- TCP 面向连接，UDP 面向数据报。
- 非阻塞 socket 需要处理 `EAGAIN`。
- epoll ET 模式下，事件到达后要循环读写，直到返回 `EAGAIN`。
- 服务器关闭连接时要从 epoll 中移除文件描述符并释放资源。
