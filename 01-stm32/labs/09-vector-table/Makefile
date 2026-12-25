# Makefile —— 09-vector-table（向量表的 C 结构体写法，单镜像）
#
#   make          构建 vtab.elf/.bin
#   make flash    烧录（插板子）
#   make verify   真机验证：1.5s 和 2.0s 各读一次 g_systick_count，
#                 数值变了 = 硬件确实在查这张 C 结构体表
#   make probe    读向量表头 4 个字 + pc/msp（arm-clang.mk 自带）

BOARD  ?= f103rb
TARGET := vtab
SRCS   := vector.c main.c

include ../../../mk/arm-clang.mk

verify: $(TARGET).elf
	@ADDR=$$($(NM) $(TARGET).elf | awk '/ g_systick_count$$/{print $$1}'); \
	echo "g_systick_count @ 0x$$ADDR"; \
	$(OPENOCD_CMD) -f $(BOARD_OPENOCD_CFG) \
	  -c init -c "reset run" -c "sleep 1500" -c halt \
	  -c "echo {=== t+1.5s ===}" -c "mdw 0x$$ADDR 1" \
	  -c resume -c "sleep 500" -c halt \
	  -c "echo {=== t+2.0s：变了 = 硬件在查这张 C 结构体表 ===}" -c "mdw 0x$$ADDR 1" \
	  -c "echo {=== VTOR（纯裸机应为 0）===}" -c "mdw 0xE000ED08 1" \
	  -c "echo {=== g_blink_period（应为 0x1f4=500，.data 搬运的证据）===}" \
	  -c "mdw $$($(NM) $(TARGET).elf | awk '/ g_blink_period$$/{print "0x"$$1}') 1" \
	  -c resume -c shutdown
