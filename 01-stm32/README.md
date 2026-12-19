# 01-stm32 —— 《裸机C编程》逐**小节**笔记

> **freestanding 路径 · 第 1 站（含第 2 站）**：书 ch01–ch18 是从零起步的裸机 C——
> `-nostdlib`、自己写启动/向量表/链接脚本，回答"上电到 main 之间发生了什么"；
> `labs/02-libopencm3`、`03-hal` 则是第 2 站（同一片 freestanding 空地上借库/HAL 的轮子）。
> 地基篇 [00-mental-model](00-mental-model/00.1~00.3-没有操作系统的C语言-操作硬件的三个手段-没有GCC行不行.md#001-没有操作系统的-c-语言freestanding) 先把 freestanding 概念钉死，再进书。
> 全路径主线见[仓库顶层 README](../README.md#这是一条-freestanding-学习路径)。
>
> 本目录 = 书 + 实验：笔记章节直接平铺在本目录下（00–21 + 附录），
> 实验收在 [labs/](labs/README.md)（00-toolchain-clang → 07-hello，共 9 个）。

> 教材：**《裸机C编程：嵌入式系统C程序设计》**（[美] 斯蒂芬·欧林 Stephen Oualline 著，黄俊彬 译，
> 机械工业出版社 2025，"电子与嵌入式系统设计译丛"，ISBN 9787111792017）
> 原书：*Bare Metal C: Embedded Programming for the Real World*, No Starch Press, 2022。
> 原书配套：NUCLEO-F030R8（Cortex-M0）+ arm-none-eabi-gcc + System Workbench for STM32。
> **本仓库的板子是 NUCLEO-F103RB（Cortex-M3），工具链主线是 clang + ld.lld**——
> 所以每篇笔记都会写清"书里怎么做 / 我这里怎么做"。

定位：**只记"我理解的 + 我实测的"，不抄书**。
纪律：**先跑通，后落笔**；没实测的不写结论。

---

## 设备图鉴：进书前先看一眼「外设长什么样」

读笔记时想直观看到 ADC、定时器这些「设备」是什么样子，先看清一件事：
**它们在 MCU 硅片里，是片内外设，不是能拍照的零件**——[19.5](19-systick-and-timer/19.4~19.7-三种等待的对比-通用定时器TIM2TIM3-时间相关的三个经典Bug-与PC和LDD-侧对照与最小可跑.md#195-通用定时器-tim2tim3)
已经写明「板上没有对应的独立芯片」。能拍照的是板卡、芯片封装、晶振、外置模块那一层。

![STM32 设备图鉴总览：左侧是能拍照的实物层，右侧是只能画框图的片内外设层](../hardware/figures/mcu-peripherals-map.svg)

> 图就直接在这篇里，已经显示在上面，不用点开；看不清就把页面放大。
> 具体到某个外设：ADC 结构框图嵌在 [5.3 循环](05-control-flow-button/5.1~5.3-if-if-else-循环.md#53-循环)，
> TIM2 结构框图嵌在 [19.5 通用定时器](19-systick-and-timer/19.4~19.7-三种等待的对比-通用定时器TIM2TIM3-时间相关的三个经典Bug-与PC和LDD-侧对照与最小可跑.md#195-通用定时器-tim2tim3)，
> 时钟树图嵌在 [21.1 时钟树原理](21-clock-tree/21.1~21.2-时钟树原理-为什么外设时钟要先开.md#211-时钟树原理为什么-8-mhz-晶振能跑-72-mhz)；集中索引与「实物照片怎么补」见
> [hardware/README §6](../hardware/README.md)。
>
> 图鉴回答「它是什么」；想知道「片内走总线、出芯片才走 UART/SPI/I²C/CAN」这条**通信分层**，
> 看 [hardware/README §6.5](../hardware/README.md) 的两层链路图与三处辨误，
> 四协议对比收口见 [24.4](24-can-bus/24.1~24.4-CAN的定位与物理层-报文ID与仲裁-错误检测与容错-SPII²CUARTCAN四协议对比.md#244-spi--i²c--uart--can-四协议对比表)。
> 再往里一层「AHB 和 APB 本身是什么、桥干什么、F103 上各挂谁」，看
> [hardware/README §6.6](../hardware/README.md) 与 [21.1 时钟树原理](21-clock-tree/21.1~21.2-时钟树原理-为什么外设时钟要先开.md#211-时钟树原理为什么-8-mhz-晶振能跑-72-mhz)。
> 最底下一层「寄存器是载体、总线是通道」：三条访问路径与 `|=`/`&=~` 的反汇编对照，
> 看 [hardware/README §6.7](../hardware/README.md) 与 [00.2 操作硬件的三个手段](00-mental-model/00.1~00.3-没有操作系统的C语言-操作硬件的三个手段-没有GCC行不行.md#002-操作硬件的三个手段mmio--volatile--位运算)。

---

## 一、目录规范（2026-09-27 改版：一章一篇 → 一小节一篇）

```
01-stm32/
├── README.md                       ← 本文件：全书索引
├── 00-mental-model/                ← 地基篇（书里没有，自己补的）
│   ├── README.md
│   ├── 00.1-没有OS的C语言.md
│   ├── 00.2-操作硬件的三个手段.md
│   └── 00.3-没有GCC行不行.md
├── 01-hello-world/                 ← 第 1 章
│   ├── README.md                   ← 章导航
│   ├── 1.1-安装GCC.md
│   └── ...
├── 03-embedded-system-programming/ ← 第 3 章
│   ├── README.md                   ← 章导航
│   ├── 3.1-使用NUCLEO-F030R8开发板.md
│   └── ... 3.10-其他问题.md
└── labs/                           ← 实验（00-toolchain-clang → 07-hello）
```

**三条规则**：

1. **一个二级小节 = 一个文件**，文件名 `X.Y-小节名.md`，文件首行标题就是 `# X.Y 小节名`；
2. **三级小节**（如 1.3.1、4.2.5、11.7.4）不单独开文件，作为所属小节笔记里的 `###` 标题；
3. **每章一个目录** `NN-英文slug/`，目录内放 `README.md` 做本章导航。

> **为什么改**：原来一章一篇（400+ 行、2 万字节），信息密度太高，翻不动也记不住。
> 按小节拆之后每篇 50–120 行，**读一节 = 读一篇**。

**每篇固定体例**：

```
# X.Y 小节名
> 书：第 N 章 … · X.Y …（原书 pXX）
> 上一篇 / 下一篇 / 对应实验
## 书这一节讲什么                    ← 一句话概括原书内容
## （正题，若干节）                  ← 我的实测 / 展开 / 与 PC、LDD- 对照
## 坑点（书 / 常识怎么说 / 实际是什么）  ← 统一表格
## 衔接                              ← 通向哪几篇
## 代码自测                          ← <details> 折叠 Q&A，2–5 题
```

---

## 二、全书索引（18 章 + 附录 + 补充篇）

图例：✅ 已按小节拆分（点目录进去） ｜ 🚧 尚未拆分，暂时指向章级旧笔记

### 第一部分 嵌入式编程（书第 1–12 章）

| 章 | 标题 | 原书页 | 小节 | 状态 |
|---|---|---|---|---|
| 00 | **地基篇**（自加，书里没有） | —— | 00.1–00.3 | ✅ [目录](00-mental-model/README.md) |
| 01 | Hello World | 3–15 | 1.1–1.8 | ✅ [目录](01-hello-world/README.md) |
| 02 | 集成开发环境介绍 | 16–26 | 2.1–2.6 | 已移至 [06-embedded-ide/](../06-embedded-ide/README.md)（IDE 话题，不属裸机主线，2026-12-18） |
| 03 | 嵌入式系统编程 | 27–43 | 3.1–3.10 | ✅ [目录](03-embedded-system-programming/README.md) |
| 04 | 数字和变量 | 44–64 | 4.1–4.12 | ✅ [目录](04-numbers-and-bitops/README.md) |
| 05 | 决策和控制语句 | 65–77 | 5.1–5.14 | ✅ [目录](05-control-flow-button/README.md) |
| 06 | 数组、指针和字符串 | 78–88 | 6.1–6.5 | ✅ [目录](06-arrays-pointers-strings/README.md) |
| 07 | 局部变量和函数 | 89–97 | 7.1–7.6 | ✅ [目录](07-stack-frame-functions/README.md) |
| 08 | 复杂数据类型 | 98–118 | 8.1–8.15 | ✅ [目录](08-complex-types/README.md) |
| 09 | STM 上的串口输出 | 119–134 | 9.1–9.7 | ✅ [目录](09-uart-serial/README.md) |
| 10 | 中断 | 135–153 | 10.1–10.5 | ✅ [目录](10-interrupts/README.md) |
| 11 | 链接器 | 154–173 | 11.1–11.6 | ✅ [目录](11-linker/README.md) |
| 12 | 预处理器 | 174–185 | 12.1–12.6 | ✅ [目录](12-preprocessor/README.md) |

### 第二部分 用于大型机器的 C 语言编程（书第 13–18 章）

> 这部分**不在板子上跑**，跑在 Mac/Linux 这类"大型机器"上。
> 与 TLPI 主线高度重叠，本轨只记"和裸机那半本对照时才有意思的点"，不做 TLPI 的重复劳动。

| 章 | 标题 | 原书页 | 小节 | 状态 |
|---|---|---|---|---|
| 13 | 动态内存 | 189–201 | 13.1–13.4 | ✅ [目录](13-dynamic-memory/README.md) |
| 14 | 缓冲文件 I/O | 202–211 | 14.1–14.6 | ✅ [目录](14-buffered-file-io/README.md) |
| 15 | 命令行参数和原始 I/O | 212–218 | 15.1–15.4 | ✅ [目录](15-cli-args-raw-io/README.md) |
| 16 | 浮点数 | 219–226 | 16.1–16.7 | ✅ [目录](16-floating-point/README.md) |
| 17 | 模块化编程 | 227–239 | 17.1–17.6 | ✅ [目录](17-modular-programming/README.md) |
| 18 | 后记 | 240–242 | 18.1–18.5 | ✅ [目录](18-next-steps/README.md) |
| 附 | 项目创建清单 | 243 | A.1–A.3 | ✅ [目录](A-project-checklist/README.md) |

### 补充篇（书里没写，但裸机上必须会）

| 篇 | 主题 | 对应实验 | 状态 |
|---|---|---|---|
| ch19 | SysTick / 通用定时器：裸机的"时间"从哪来 | `labs/06-timer` | ✅ [目录](19-systick-and-timer/README.md)（19.1–19.7） |
| ch20 | 从裸机到 FreeRTOS：任务/调度/队列/信号量的落点 | `02-freertos/labs/01-hello-task` | ✅ [目录](20-towards-freertos/README.md)（20.1–20.3，先行讲解篇，实验未做、实测待补） |
| ch21 | 时钟树（RCC/PLL）：为什么 8MHz 晶振能跑 72MHz | —— | ✅ [目录](21-clock-tree/README.md)（21.1–21.2，先行讲解篇，实测待补） |
| ch22 | I²C 总线协议：两根线、四信号、读写时序、上拉电阻、多设备 | 顶层实验 1（I2C 传感器采集，未做） | ✅ [目录](22-i2c-protocol/README.md)（22.1–22.5，先行讲解篇，时序按规范推演、无真机波形） |
| ch23 | UART 板级定位 + SPI/I²C/UART 三协议对比 + STM32 侧 USART：异步 vs 同步、寻址、点对点 vs 总线、协议/外设/引脚三层 | 顶层面试备战题①传感器 / 题② UART/RS485 帧处理 | ✅ [目录](23-uart-protocol-comparison/README.md)（23.1–23.3，先行讲解篇，无真机波形、速率仅量级；23.3 寄存器按 RM0008 未实跑） |
| ch24 | CAN 总线：差分物理层 + 120 Ω 终端 + 多主机 + 报文 ID 逐位仲裁 + CRC/错误帧/Bus Off；末篇四协议收口 | 顶层面试备战岗画像含 CAN；F407 板载 TJA1050（可做的真机落点） | ✅ [目录](24-can-bus/README.md)（24.1–24.4，先行讲解篇，按 CAN 2.0/ISO 11898 规范整理，**未上板、无波形**） |

---

## 三、稳定小节 vs 会过期的小节（决定你怎么读这本书）

| 类型 | 例子 | 读法 |
|---|---|---|
| **不会过期**（机制） | 1.5 编译器四步、4.4 位操作控寄存器、7.4 堆栈帧、11.x 链接器、12.x 预处理器 | 精读，笔记已展开实测 |
| **会过期**（工具操作） | 1.1 装 GCC、1.2 下载系统工作台、2.1 用 System Workbench | 速读，笔记已换成 2026 年的等价做法 |
| **书里没有**（工程必需） | 启动文件逐行、SysTick、时钟树、FreeRTOS、I²C 协议 | 看补充篇 |

判据一句话：**属于"某个工具怎么用"的会过期，属于"计算机怎么工作"的不会。**

---

## 四、与根 README 学习路线的映射（实验编号 → 书章号）

根 `README.md` 那张"学习路线"表按**实验**编号（0–8），本目录按**书章**编号（1–18）。
对应关系统一在这一处，避免两边各说各话：

| 根 README 实验编号 | 主题 | 本书笔记 |
|---|---|---|
| 0 | 工具链（clang + ld.lld） | [01 Hello World](01-hello-world/README.md) |
| 1 | 烧录链路 + OpenOCD/ST-Link | [02 IDE](../06-embedded-ide/README.md) |
| 2 | 启动文件、向量表、上电到 main | [03 嵌入式系统编程](03-embedded-system-programming/README.md) |
| 3 | 链接脚本（Flash/RAM 布局） | [11 链接器](11-linker/README.md) |
| 4 | 寄存器与 CMSIS 头（GPIO 点灯） | 03 / 04 |
| 5 | 时钟树与 UART | 09（+ 补充 ch21） |
| 6 | 中断与 EXTI | 10 |
| 7 | SysTick / 定时器 | [补充 ch19](19-systick-and-timer/README.md) |
| 8 | FreeRTOS 任务/调度/队列 | [补充 ch20](20-towards-freertos/README.md) |

---

## 五、工具链事实（写在这，避免每篇重复）

- **不用 GCC 的一条**（主线）：micromamba `cdev` 环境里的
  clang 23.1.0 + ld.lld + llvm-objcopy/objdump/readelf/nm/size
- **GNU 一条**（只在需要 gdb 时用）：
  `~/.local/arm-gnu-toolchain-14.2.rel1-darwin-arm64-arm-none-eabi/bin/arm-none-eabi-gdb`
- **调试服务器**：`~/.local/xpack-openocd-0.12.0-7/bin/openocd`（xPack 0.12.0，darwin-arm64）
  - 配置：`01-stm32/labs/02-libopencm3/openocd/f103rb.cfg`（NUCLEO 板载 ST-Link）
  - gdb server 端口 3333，telnet 4444
- 板子：**NUCLEO-F103RB**，ST-Link V2J28M18、Cortex-M3 r1p1、DPIDR `0x1ba01477`、
  device id `0x20036410`、Flash 128 KiB、RAM 20 KiB（`_estack = 0x20005000`）

**要不要装 GCC / 要不要装 CubeIDE**：

| 你的需求 | 建议 |
|---|---|
| 寄存器级裸机（本仓库路线） | **都不用装**，clang + make + openocd 已实测跑通 |
| 图形配时钟树/引脚，或用 HAL/LL | 装**独立 CubeMX**（不连带 Eclipse） |
| 要外设寄存器位域视图 / FreeRTOS 线程视图 | VSCode + Cortex-Debug + SVD（复用现有 openocd） |
| 公司标准 / 要一键复现别人的工程 | 装完整 STM32CubeIDE |

> 附：STM32CubeIDE 2.1.0 起**内置两套工具链**（GNU tools for STM32 基于 GCC 14.3.rel1
> **和** STARM-Clang 21.1.1），并提供 **macOS AArch64 原生包**。

---

## 五·补、C 语言索引：不想打开 `.c` 实验源码时看哪里

这个仓库的实验源码在 `labs/`，但**核心 C 写法已经写进对应笔记**。
下面这张表按“我看到了什么 C 符号”索引，点进去就是逐句拆解，不需要先打开 `main.c`。

| 想弄清的 C 写法 | 直接看哪篇 | 笔记里已经写的内容 |
|---|---|---|
| `GPIOA` 是不是指针、`->`、`\|=`、`1u << 5`、BSRR | [3.1 使用 NUCLEO-F030R8 开发板](03-embedded-system-programming/3.1~3.3-使用NUCLEO-F030R8开发板-建立嵌入式项目-你的第一个嵌入式程序.md#31-使用-nucleo-f030r8-开发板) | §2.4⑤ 把 CMSIS 指针风格和本文宏风格对照，逐拆 `GPIOA->ODR \|= (1u << 5)` |
| `#define`、强制类型转换、`volatile`、`&= ~mask`、`main(void)`、`for(;;)` | [3.3 你的第一个嵌入式程序](03-embedded-system-programming/3.1~3.3-使用NUCLEO-F030R8开发板-建立嵌入式项目-你的第一个嵌入式程序.md#33-你的第一个嵌入式程序) | 「先读懂程序里的 C 语言」整节，按点灯源码逐句解释 |
| 函数指针 `typedef void (*isr_t)(void)`、`extern`、指针自增 `*dst++ = *src++`、`static inline`、`uintptr_t` | [19.7 与 PC 和 LDD- 侧对照与最小可跑](19-systick-and-timer/19.4~19.7-三种等待的对比-通用定时器TIM2TIM3-时间相关的三个经典Bug-与PC和LDD-侧对照与最小可跑.md#197-与-pc-和-ldd--侧对照与最小可跑) | §1.1 专门拆完整 freestanding 单文件程序里的 C 语法 |
| 位运算、`1u << n`、`~mask`、`\|=`、`&=` 为什么能改寄存器 | [4.12 用位操作控制内存映射 IO 寄存器](04-numbers-and-bitops/4.10~4.12-有符号整数的补码表示-缩写运算符-用位操作控制内存映射IO寄存器.md#412-用位操作控制内存映射-io-寄存器) | 位掩码与 MMIO 寄存器的对应关系 |
| 结构体、`typedef`、函数指针 | [8.13 typedef](08-complex-types/8.13~8.15-typedef-函数指针与typedef-typedef和struct.md#813-typedef)、[8.14 函数指针与 typedef](08-complex-types/8.13~8.15-typedef-函数指针与typedef-typedef和struct.md#814-函数指针与-typedef)、[8.15 typedef 和 struct](08-complex-types/8.13~8.15-typedef-函数指针与typedef-typedef和struct.md#815-typedef-和-struct) | 复杂类型的 C 语言本体 |
| 数组、指针、`&`、`*`、指针算术 | [6.1 数组](06-arrays-pointers-strings/6.1~6.5-数组-底层细节-数组和指针算术-数组溢出-字符和字符串.md#61-数组)、[6.2 底层细节：指针](06-arrays-pointers-strings/6.1~6.5-数组-底层细节-数组和指针算术-数组溢出-字符和字符串.md#62-底层细节指针)、[6.3 数组和指针算术](06-arrays-pointers-strings/6.1~6.5-数组-底层细节-数组和指针算术-数组溢出-字符和字符串.md#63-数组和指针算术) | C 指针与内存模型 |
| 预处理宏、条件编译、`#include` | [12 预处理器](12-preprocessor/README.md) | 第 12 章 6 篇逐节讲 `#define` / `#if` / 头文件 |
| `static`、作用域、函数参数、栈帧 | [7 局部变量和函数](07-stack-frame-functions/README.md) | 第 7 章逐节讲函数与局部变量 |

> 规则：**凡是实验源码里出现的、容易误读的 C 语法，优先就地补进对应小节笔记**；
> `labs/` 里的实测源码保持原样，不因为写讲解而改实验逻辑。

---

## 五·补二、板卡实物对照：图上编号 → 该看哪篇

![NUCLEO-F103RB 板卡标注：①–⑪ 编号，右侧是完整图例](../hardware/figures/nucleo-f103rb-board-annotated.jpg)

> 同一张实物图按「本节涉及板上哪个位置」嵌进多篇笔记，每篇都写明本节对应哪个编号。
> ①–⑪ 的完整定义、LED 编号辨误见 [`hardware/README.md`](../hardware/README.md)。

| 想弄清的板上部件 | 编号 | 直接看哪篇 |
|---|---|---|
| GPIO 输出 / 点灯 / `ODR` / `BSRR` / 位操作 | ⑧ | [3.3 你的第一个嵌入式程序](03-embedded-system-programming/3.1~3.3-使用NUCLEO-F030R8开发板-建立嵌入式项目-你的第一个嵌入式程序.md#33-你的第一个嵌入式程序)、[4.12 用位操作控制 MMIO](04-numbers-and-bitops/4.10~4.12-有符号整数的补码表示-缩写运算符-用位操作控制内存映射IO寄存器.md#412-用位操作控制内存映射-io-寄存器) |
| GPIO 输入 / 按键 / 上下拉 / EXTI | ⑤ ⑪ | [5.6 使用按钮](05-control-flow-button/5.4~5.6-while-for-使用按钮.md#56-使用按钮)、[5.8 选择下拉电路](05-control-flow-button/5.7~5.9-初始化-选择下拉电路-获取按钮状态.md#58-选择下拉电路)、[10.5 完整程序](10-interrupts/10.1~10.5-轮询与中断-串口IO中断-中断例程-用缓冲区提速-完整程序.md#105-完整程序) |
| **内存包括哪些**（Flash / SRAM / 堆 / 栈） | ⑨ | [11.1 编译和链接的内存模型](11-linker/11.1~11.3-编译和链接的内存模型-链接过程-链接器定义的符号.md#111-编译和链接的内存模型)、[13.1 堆](13-dynamic-memory/13.1~13.4-基本堆分配和释放-链表-Valgrind-GCCAddressSanitize.md#131-基本堆分配和释放)、[7.4 栈帧](07-stack-frame-functions/7.4~7.6-栈帧-递归-编程风格.md#74-栈帧) |
| 时钟从哪来 / 为什么要先开外设时钟 | ④ ⑨ | [21.1 时钟树原理](21-clock-tree/21.1~21.2-时钟树原理-为什么外设时钟要先开.md#211-时钟树原理为什么-8-mhz-晶振能跑-72-mhz)、[21.2 为什么外设时钟要先开](21-clock-tree/21.1~21.2-时钟树原理-为什么外设时钟要先开.md#212-为什么外设时钟要先开rcc-门控与-rcc_clock_setup_pll) |
| 复位 / 向量表 / 上电流程 | ⑥ ⑨ | [3.2 建立嵌入式项目](03-embedded-system-programming/3.1~3.3-使用NUCLEO-F030R8开发板-建立嵌入式项目-你的第一个嵌入式程序.md#32-建立嵌入式项目)、[19.7 最小可跑](19-systick-and-timer/19.4~19.7-三种等待的对比-通用定时器TIM2TIM3-时间相关的三个经典Bug-与PC和LDD-侧对照与最小可跑.md#197-与-pc-和-ldd--侧对照与最小可跑) |
| 烧录 / 调试 / 连不上板子 | ① ② ③ | [3.6 调试应用程序](03-embedded-system-programming/3.4~3.6-探索构建过程-探索项目文件-调试应用程序.md#36-调试应用程序)、[3.10 其他问题](03-embedded-system-programming/3.7~3.10-逐步执行程序-总结-编程问题-其他问题.md#310-其他问题) |
| 串口 / I²C / CAN 从哪些引脚出 | ⑩ ⑨ | [23.1 UART 板级定位](23-uart-protocol-comparison/23.1~23.3-UART的板级定位-SPII²CUART三协议浓缩对比-STM32侧的USART.md#231-uart-的板级定位异步点对点与两个例外)、[22.1 I²C 协议基础](22-i2c-protocol/22.1~22.5-两根线四个信号地址帧与时钟延展-一次完整读写-开漏输出与上拉电阻-一条总线挂多个设备-STM32侧的I2C1I2C2.md#221-两根线四个信号地址帧与时钟延展)、[24.1 CAN](24-can-bus/24.1~24.4-CAN的定位与物理层-报文ID与仲裁-错误检测与容错-SPII²CUARTCAN四协议对比.md#241-can-的定位与物理层差分终端电阻多主机) |
| 电源 / 3V3 / GND / ADC 排针 | ⑪ ⑦ | [00.2 操作硬件的三个手段](00-mental-model/00.1~00.3-没有操作系统的C语言-操作硬件的三个手段-没有GCC行不行.md#002-操作硬件的三个手段mmio--volatile--位运算)、[5.8 选择下拉电路](05-control-flow-button/5.7~5.9-初始化-选择下拉电路-获取按钮状态.md#58-选择下拉电路) |

> 覆盖范围：本书 **26 个章节导航全部内嵌这张图**，另有 **34 篇**直接对应板上部件的小节正文内嵌并逐篇注明编号。
> 纯 C 语法篇（数组、预处理、浮点等）不重复贴图——它们不对应某个具体元件，但翻到该章导航仍能看到板子。
> 图放在 `hardware/figures/`，`labs/` 实验源码一行未改。

---

## 六、进度

| 批次 | 范围 | 篇数 | 状态 |
|---|---|---|---|
| 第 1 批 | 00 地基篇 3 篇 + 01（8 篇）+ 02（6 篇） | **17 篇 + 3 个章导航** | ✅ 2026-09-27 |
| 第 2 批 | 03（10）+ 04（12）+ 05（14） | 36 篇 | ✅ 2026-09-28 完成：03（10）+ 04（12）+ 05（14）+ 3 个章导航 |
| 第 3 批 | 06（5）+ 07（6）+ 08（15） | 26 篇 | ✅ 2026-09-28 完成：06（5）+ 07（6）+ 08（15）+ 3 个章导航 |
| 第 4 批 | 09（7）+ 10（5）+ 11（6） | 18 篇 | ✅ 2026-09-28 完成：09（7）+ 10（5）+ 11（6）+ 3 个章导航 |
| 第 5 批 | 12–18 + 附录 + 补充篇（6+4+6+4+7+6+5+1+3） | 42 篇 | ✅ 2026-09-28 完成：12（6）+ 13（4）+ 14（6）+ 15（4）+ 16（7）+ 17（6）+ 18（5）+ 7 个章导航；附录 + ch19 待办 |
| 第 6 批 | 补充篇 ch19（7 篇 + 1 章导航） | 8 篇 | ✅ 2026-09-28 完成：19.1–19.7 + 章导航；⭐ 实测发现「向量表不写 ISR → 被 --gc-sections 删掉」（text 124→52，链接不报错） |
| 第 7 批 | 附录（A.1–A.3 + 1 导航） | 4 篇 | ✅ 2026-09-28 完成：从零实测建了一个能链出 .bin 的最小工程（3 文件 37 行 → 228 B）；⭐ 实测 6 条「做错」里 **5 条静默通过**（漏 KEEP → 向量表被删、226→206 B） |
| 第 8 批 | 补充篇 ch20（3 篇）+ ch21（2 篇）+ 2 个章导航 | 7 篇 | ✅ 2026-10-08 完成：20.1–20.3（任务/调度的硬件落点、队列与信号量、什么时候该上 RTOS）+ 21.1–21.2（时钟树原理、外设时钟门控）。**先行讲解篇**——对应实验（02-freertos/labs/01-hello-task、PLL 实配）未做，实测数据待实验落地后补 |

> **全书 18 章 + 附录 + 补充篇 ch19–ch24 已全部完毕**
> —— 实测清点：**150 篇小节笔记 + 23 个章导航**（00(3) 01(8) 02(6) 03(10) 04(12) 05(14) 06(5) 07(6)
> 08(15) 09(7) 10(5) 11(6) 12(6) 13(4) 14(6) 15(4) 16(7) 17(6) 18(5) 19(7) 20(3) 21(2) 附录(3)）。
> ch20 / ch21 为先行讲解篇：机制原理写清、落点标明，实测数据待对应实验落地后补（章导航已注明）。

**同步落地的实验**（笔记里的实测数据全部来自这里）：

| 实验目录 | 对应书 | 状态 |
|---|---|---|
| [`01-stm32/labs/00-toolchain-clang`](labs/00-toolchain-clang/README.md) | 1.1 | ✅ 主机侧 |
| [`01-stm32/labs/01-bare-metal`](labs/01-bare-metal/README.md) | 3.1–3.3 的启动部分 | ✅ 真机实测 |
| [`01-stm32/labs/02-libopencm3`](labs/02-libopencm3/README.md) | 2.x 的库路线 | ✅ |
| [`01-stm32/labs/03-gpio-blink`](labs/03-gpio-blink/README.md) | **3.3–3.7（本章核心）** | ✅ 真机实测（烧录 Verified OK、gdb 单步、探针） |
| [`01-stm32/labs/07-hello`](labs/07-hello/README.md) | 工具台参考实验（Makefile 4 行） | ✅ 编译实测 |

完整实验线说明（三条轨道）见 [labs/README.md](labs/README.md)。
