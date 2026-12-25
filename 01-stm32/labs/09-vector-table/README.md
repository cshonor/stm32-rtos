# 09-vector-table：用 C 结构体铺一张硬件向量表（libopencm3 风格）

> 状态：✅ **真机已验收**（2026-12-25，NUCLEO-F103RB）

对应笔记 [10-interrupts §7.1 向量表](../../10-interrupts/10.1~10.5-轮询与中断-串口IO中断-中断例程-用缓冲区提速-完整程序.md)
与视频课里的 libopencm3 `cm3/vector.h`——把那张大结构体**手写一遍并真机验证**。

## 和 01-bare-metal 的分工

同一个东西的两套写法：

| | 01-bare-metal `startup.S` | 本实验 `vector.c` |
|---|---|---|
| 语言 | 汇编（`.word` 逐项铺） | **C 结构体**（libopencm3 风格） |
| 保留洞 | `.word 0` 逐格填 | `reserved_x001c[4]` 占位成员 |
| 兜底 | `.weak` + `.thumb_set` | `__attribute__((weak, alias))` |
| 第 0 项 | 注释说明"是数据" | **类型就是 `unsigned int *`**，和函数指针区分开 |

笔记 §7.1.4 里那五个嚼点，这个 lab 每一个都能跑给你看。

## 文件

- `vector.c`：向量表本体（`.isr_vector` 段）+ Reset_Handler（搬 `.data` / 清 `.bss` / 进 main）
  + Default_Handler + 8 个弱别名
- `main.c`：SysTick 1ms 中断数（强符号 ISR）+ 每 500 个数翻一次 LED（PA5/LD2）
- `linker.ld`：单镜像 128K；`KEEP(*(.isr_vector))` + 对齐/位置 ASSERT
- `Makefile`：`make` / `make flash` / **`make verify`（本实验的验收动作）**

## 真机验收记录（2026-12-25）

静态（`llvm-objdump -s -j .isr_vector`）：

```
0x08000000: 0x20005000   ← 第 0 项 = _estack（数据，偶数）
0x08000004: 0x08000065   ← Reset_Handler（0x08000064|1，Thumb 位）
0x08000008: 0x08000061   ← NMI → Default_Handler（弱别名解析成功）
0x0800003c: 0x080000bb   ← 第 15 项 SysTick → 真 ISR（0x080000ba|1）★
```

烧录后 SWD 读回（`make verify`）：

| 观测点 | 实测 | 证明 |
|---|---|---|
| `g_systick_count` @t+1.5s | 1673 | — |
| `g_systick_count` @t+2.0s | 2175（Δ502 / 500ms） | **硬件每 1ms 查表第 15 项跳 ISR** ✅ |
| VTOR | 0 | 纯裸机，表就在默认位置 ✅ |
| `g_blink_period` | 500 | `.data` 搬运生效 ✅ |
| `msp` | 0x20005000 | 第 0 项被硬件装进了 MSP ✅ |

## 坑点（本实验自带演示）

1. **ISR 名字错一个字母 = 静默不触发**：表里填的名字和定义不一致时，
   弱别名兜底到 Default_Handler，硬件照常跳——只是永远轮不到你的代码。
2. `main.c` 里 `#if 0` 包着一段故意踩坑代码：打开后写非法地址触发
   HardFault → 落进 Default_Handler，`make probe` 看 pc 停在原地、
   xPSR 的 IPSR 字段 = 3。
3. `.data` 只有 4 字节（`g_blink_period`）、`.bss` 只有 4 字节
   （`g_systick_count`）——镜像才 312 字节，但这 8 字节 RAM 就是
   Reset_Handler 存在过的全部证据。
