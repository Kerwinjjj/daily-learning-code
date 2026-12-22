# ==================== 编译器配置 ====================

CC = gcc
# 指定使用 gcc 编译器

CFLAGS = -Wall -Wextra -g
# -Wall：开启常见警告
# -Wextra：开启更多警告
# -g：生成调试信息，方便以后使用 GDB


# ==================== 项目文件配置 ====================

TARGET = app
# 最终生成的可执行文件名称

OBJS = main.o sensor.o
# 需要参与链接的目标文件


# ==================== 默认编译目标 ====================

all: $(TARGET)
# 执行 make 时，默认生成 app


# ==================== 链接规则 ====================

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^
# 将 main.o 和 sensor.o 链接起来
# -o：指定生成文件的名称
# $@：代表目标文件，也就是 app
# $^：代表所有依赖文件，也就是 main.o sensor.o


# ==================== 编译规则 ====================

main.o: main.c sensor.h
# main.o 依赖 main.c 和 sensor.h

sensor.o: sensor.c sensor.h
# sensor.o 依赖 sensor.c 和 sensor.h

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
# 将 .c 文件编译成 .o 文件
# -c：只编译，不进行链接
# $<：代表第一个依赖文件，也就是 .c 文件
# $@：代表生成的 .o 文件


# ==================== 清理规则 ====================

clean:
	rm -f $(OBJS) $(TARGET)
# 删除目标文件和最终生成的可执行文件
# -f：文件不存在时也不报错


# 声明 all 和 clean 是伪目标
.PHONY: all clean
