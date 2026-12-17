# Makefile —— 08-bootloader/bootloader（烧到 0x08000000，占前 16K）
#
#   make                        构建 bl.elf/.bin（链接脚本 ASSERT 卡住 ≤16K）
#   make flash                  烧到 0x08000000（ boards/f103rb.mk 默认起始地址）
#   make BOARD_FLASH_ORIGIN=0x08004000 flash   ← App 目录专用，别在这里用
#
# 烧录顺序：先烧 ../app（0x08004000），再烧本目录（0x08000000）——
# 反过来先烧 BL 且里面没有合法 App 向量，上电即 HardFault（向量表第 0/1 字是 0xFF）。

BOARD  ?= f103rb
TARGET := bl
SRCS   := startup.S main.c ../uart.c

CFLAGS += -I..

include ../../../../mk/arm-clang.mk
