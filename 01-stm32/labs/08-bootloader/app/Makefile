# Makefile —— 08-bootloader/app（链接到 0x08004000，烧录也要烧到那里）
#
#   make                                  构建 app.elf/.bin
#   make BOARD_FLASH_ORIGIN=0x08004000 flash   ← 烧到 App 区（必须带这个覆盖）
#
# 不带覆盖直接 make flash 会把 App 烧到 0x08000000，覆盖掉 Bootloader。

BOARD  ?= f103rb
TARGET := app
SRCS   := startup.S main.c ../uart.c

CFLAGS += -I..

include ../../../../mk/arm-clang.mk
