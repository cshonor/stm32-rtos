# Makefile —— 02-freertos/labs/01-hello-task
#
# 在 01-stm32/labs/03-gpio-blink 的 clang 工具链（mk/arm-clang.mk）上叠 FreeRTOS：
#   - 内核源码：third_party/freertos-kernel（子模块，V11.3.3）
#   - 只取 tasks/queue/list + portable/GCC/ARM_CM3/port.c + MemMang/heap_4.c（labs/README）
#   - port 层一行不改；FreeRTOSConfig.h 用宏把 port 的 SVC/PendSV/SysTick 实现
#     改名回向量表里的名字（SVC_Handler/PendSV_Handler/SysTick_Handler）
#
#   make          构建 hello_task.elf/.bin + 段大小 + RAM 账
#   make flash    烧录（openocd + ST-Link）
#   make gdb      停在 Reset_Handler；看任务切换就 `break xPortPendSVHandler`
#
# 前置（首次）：git submodule update --init   （拉 third_party/freertos-kernel）

BOARD  ?= f103rb
TARGET := hello_task
SRCS   := startup.S main.c uart.c minilib.c

KERNEL      := ../../../third_party/freertos-kernel
KERNEL_INC  := -I$(KERNEL)/include -I$(KERNEL)/portable/GCC/ARM_CM3 -I.
KERNEL_OBJS := k_tasks.o k_queue.o k_list.o k_port.o k_heap4.o

CFLAGS += $(KERNEL_INC)

include ../../../mk/arm-clang.mk

# 内核五个文件用 GNU 工具链编（arm-none-eabi-gcc 带 newlib 头，tasks.c 要 <stdlib.h>；
# 应用层仍是 clang，两边都是标准 ARM ELF 可重定位目标，ld.lld 直接链）。
# 注意放在 include 之后：GNU_PREFIX（mk/locate-tools.mk）和 BOARD_CPU（boards/*.mk）那时才有值。
GNUCC     := $(GNU_PREFIX)gcc
GNUCFLAGS := -mcpu=$(BOARD_CPU) -mthumb -ffreestanding -fno-builtin \
             -Wall -Wextra -Os -g $(KERNEL_INC)

# 内核对象加进链接（arm-clang.mk 的 .elf 规则用 $(OBJS)，追加前置即可）
OBJS += $(KERNEL_OBJS)
$(TARGET).elf: $(KERNEL_OBJS)

k_tasks.o: $(KERNEL)/tasks.c
	$(GNUCC) $(GNUCFLAGS) -c $< -o $@

k_queue.o: $(KERNEL)/queue.c
	$(GNUCC) $(GNUCFLAGS) -c $< -o $@

k_list.o: $(KERNEL)/list.c
	$(GNUCC) $(GNUCFLAGS) -c $< -o $@

k_port.o: $(KERNEL)/portable/GCC/ARM_CM3/port.c
	$(GNUCC) $(GNUCFLAGS) -c $< -o $@

k_heap4.o: $(KERNEL)/portable/MemMang/heap_4.c
	$(GNUCC) $(GNUCFLAGS) -c $< -o $@
