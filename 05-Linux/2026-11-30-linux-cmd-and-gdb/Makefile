# 段错误调试样例
# make        编译（带 -g，关闭优化，方便 gdb）
# make debug  进入 gdb
# make clean  清理

CC      = gcc
CFLAGS  = -g -Wall -O0
TARGET  = seg

all: $(TARGET)

$(TARGET): seg.c
	$(CC) $(CFLAGS) seg.c -o $(TARGET)

debug: $(TARGET)
	gdb ./$(TARGET)

clean:
	rm -f $(TARGET) *.o *.i *.s

.PHONY: all debug clean
