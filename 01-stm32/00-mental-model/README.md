# 00 地基篇 —— 读全书之前必须先钉住的四件事

> 这一部分**不属于书里任何一章**。书第 1 章直接从"装 GCC"开始，
> 但那之前有几个前提没交代清楚，不钉住的话后面每一章都会缺一块地基。

## 只看这一页（速览）

**主线一句话：** 这四篇补上读书前缺的地基——C 标准里根本没有"硬件"（freestanding 只保证一小撮头文件）→ 那硬件到底怎么被碰到（MMIO、`volatile`、位运算三招）→ 工具链只是标准的实现，不是标准本身（clang + ld.lld 实测能全程替代 GCC）→ RTOS 是软件能跨硬件，STM32 和 ESP32 是接力不是重复。

| 小节 | 一句话结论 |
|---|---|
| [00.1](00.1-没有OS的C语言.md) | 没有 OS 时 C 标准只保证 7 个头文件，`memcpy` 隐式调用和 crt0 初始化（搬 `.data`、清 `.bss`）全要你自己兜 |
| [00.1.5](00.1.5-ESP32与STM32的分工.md) | RTOS 是 C 写的软件能跨芯片；ESP32 能跑 FreeRTOS（官方 SDK 就基于它），Android 走 Linux 路线；STM32 学原理、ESP32 做项目 |
| [00.2](00.2-操作硬件的三个手段.md) | C 碰硬件只有三招：地址当寄存器用（MMIO）、`volatile` 防编译器优化、位运算改单个位 |
| [00.3](00.3-没有GCC行不行.md) | 标准管语言不管实现，clang + ld.lld 全程零 GNU 交叉工具链也能编出可烧录镜像 |

**本章最容易踩的坑：**

- `volatile` 只保证访问不被删/合并，不保证原子、不保证顺序，多核/DMA 场景就不够（00.2）
- 只写 `memcpy` 链不上——编译器内部叫的是 `__aeabi_memcpy`，且 `__aeabi_memset(dst, n, c)` 参数顺序与 `memset` 相反（00.1）
- `-fno-builtin` 挡不住结构体整体赋值生成的隐式 `memcpy`（00.1）
- `main` 不是第一个运行的函数，`Reset_Handler` 才是；`main` 返回后无处可退，必须自己兜 `for(;;)`（00.1）
- macOS 自带的 `ld` 是 Mach-O 链接器，交叉链接必须写全 `ld.lld`（00.3）

## 四篇的顺序

| 篇 | 标题 | 一句话 |
|---|---|---|
| [00.1](00.1-没有OS的C语言.md) | 没有操作系统的 C 语言 | C 标准里没有"硬件"这个词，freestanding 只保证 7 个头 |
| [00.1.5](00.1.5-ESP32与STM32的分工.md) | ESP32 与 STM32 的分工 | RTOS 是软件能跨芯片；两者是接力不是重复，ESP32 未在真机运行 |
| [00.2](00.2-操作硬件的三个手段.md) | 操作硬件的三个手段 | 地址即寄存器（MMIO）、`volatile`、位运算 |
| [00.3](00.3-没有GCC行不行.md) | 没有 GCC 行不行 | 编译器只是实现，不是标准；clang + ld.lld 实测可用 |

## 为什么这几件事要先说

| 如果不知道 | 后面会在哪里卡住 |
|---|---|
| freestanding 的边界 | [1.3](../01-hello-world/1.3-我们的第一个程序.md) 第一个程序就用 `printf`，链接期才发现没有；[1.4](../01-hello-world/1.4-改进程序和构建流程.md) 不知道为什么加 `-ffreestanding -nostdlib` |
| RTOS 是软件、能跨芯片 | [00.1.5](00.1.5-ESP32与STM32的分工.md) 会以为 ESP32 不能跑 FreeRTOS、或 STM32 和 ESP32 要从头各学一遍 |
| MMIO / `volatile` / 位运算 | [第 3 章](../03-embedded-system-programming/README.md) 点灯代码看不懂为什么必须 `volatile`；[第 4 章](../04-numbers-and-bitops/README.md) 位操作整章失去落点 |
| 编译器只是实现 | [1.1](../01-hello-world/1.1-安装GCC.md) 会以为"必须先装 GCC"，在无 root 的 Mac 上平白卡住 |

## 一句话版（先记住这四句）

1. **裸机上，"标准库"不是不存在，而是变成了你的活。**
2. **RTOS 是软件，跨芯片；STM32 学原理、ESP32 做项目，概念层只学一次。**
3. **C 碰硬件的三个手段：地址当寄存器用、`volatile` 告诉编译器别优化、位运算改单个位。**
4. **标准管语言，不管实现；`arm-none-eabi-gcc` 只是众多实现之一。**

## 读完这一部分你应该能回答

- `-ffreestanding` 和 `-nostdlib` 分别管什么？为什么两个都要加？
- 为什么叫 freestanding？它和 hosted、bare-metal 分别是什么关系？
- `.data` 为什么"初值在 Flash、变量在 RAM"？
- `volatile` 保证什么？**不**保证什么？
- 为什么栈指针 SP 不用你设？
- 换掉 GCC 之后，哪些东西必须跟着改？
- ESP32 凭什么能跑 FreeRTOS？Android 为什么不能？两块板子各学什么？

## 后续

- [第 1 章 Hello World](../01-hello-world/README.md)——工具链与四步编译流程
