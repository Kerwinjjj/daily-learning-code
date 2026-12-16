# ==============================================================
#  Makefile — 不依赖 IDE 的 C 工程构建
#  本地:  mingw32-make          Linux/macOS: make
#  用法:  make | make clean | make size | make rebuild
#  换交叉编译器:  make CROSS_COMPILE=arm-none-eabi-
# ==============================================================

CROSS_COMPILE ?=
CC      := $(CROSS_COMPILE)gcc
OBJCOPY := $(CROSS_COMPILE)objcopy
SIZE    := $(CROSS_COMPILE)size

# ---- 平台差异集中在这一处：Windows 产物带 .exe，清理命令也不同 ----
ifeq ($(OS),Windows_NT)
  EXE  := .exe
  RM_F := del /Q /F
else
  EXE  :=
  RM_F := rm -f
endif

TARGET  := app$(EXE)
SRCS    := $(wildcard *.c)
OBJS    := $(SRCS:.c=.o)
DEPS    := $(OBJS:.o=.d)

# 注意：变量赋值行末尾不写注释，注释一律放到上一行
CFLAGS   := -std=c11 -Wall -Wextra -O2 -g
CPPFLAGS := -I. -MMD -MP
LDFLAGS  :=
LDLIBS   :=

.PHONY: all clean size rebuild show

all: $(TARGET)

$(TARGET): $(OBJS)
	@echo "[LD] $@  <- $(OBJS)"
	@$(CC) $(LDFLAGS) $^ -o $@ $(LDLIBS)
	@$(SIZE) $@

%.o: %.c
	@echo "[CC] $<  ->  $@"
	@$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

size: $(TARGET)
	@$(SIZE) $<

show:
	@echo "TARGET=[$(TARGET)]"
	@echo "SRCS=[$(SRCS)]"
	@echo "OBJS=[$(OBJS)]"
	@echo "CFLAGS=[$(CFLAGS)]"

rebuild: clean all

clean:
	-$(RM_F) $(OBJS) $(DEPS) $(TARGET) 2>NUL

-include $(DEPS)
