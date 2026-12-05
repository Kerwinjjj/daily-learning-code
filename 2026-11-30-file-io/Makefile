# 文件IO demo
# make                      编译全部
# make run-copy             跑拷贝 demo
# make run-nonblock         观察非阻塞 read（管道场景）
# make clean                清理

CC      = gcc
CFLAGS  = -g -Wall -O0
TARGETS = copy nonblock_stdin

all: $(TARGETS)

copy: copy.c
	$(CC) $(CFLAGS) copy.c -o copy

nonblock_stdin: nonblock_stdin.c
	$(CC) $(CFLAGS) nonblock_stdin.c -o nonblock_stdin

run-copy: copy
	head -c 100000 /dev/urandom > src.bin && ./copy src.bin dst.bin && cmp src.bin dst.bin && echo 一致

run-nonblock: nonblock_stdin
	(sleep 4; echo hi) | ./nonblock_stdin

clean:
	rm -f $(TARGETS) *.o src.bin dst.bin

.PHONY: all run-copy run-nonblock clean
