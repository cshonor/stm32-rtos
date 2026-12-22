# STM32 + FreeRTOS + Zephyr 学习仓库（含硬件地基：电路 → 数电 → 模电）

> **定位：一条 freestanding（无操作系统）C 的学习路径。**
> 从"没有 OS，C 怎么碰到硬件"起步，经裸机 → 库 → RTOS → 工程化 RTOS 一路往上搭，
> 全程都待在 C 标准说的 **freestanding 执行环境**里（入口、启动、标准库都自己定，
> 不像 hosted 程序那样有 OS 托着）。与 `LDD-`（Linux 驱动轨，跑在 hosted + 内核态）
> 互补不混线——**一条学"自己站着"，一条学"寄宿在 OS 里"**。
> 概念源头见 [00.1 没有操作系统的 C 语言（freestanding）](01-stm32/00-mental-model/00.1~00.3-没有操作系统的C语言-操作硬件的三个手段-没有GCC行不行.md#001-没有操作系统的-c-语言freestanding)。
> **各书自成体系（1 套 C 语言前置〈6 本，从 HFT 仓迁入，编 00.9 级——全轨道共用〉+ 3 本硬件地基 + 3 本软件主线 + 1 条 ESP32 支线 + 1 本 BLE 协议专书 + 1 本数字控制专书）：笔记章节直接平铺在各书目录下
> （一打开就是 ch01、ch02…），实验收在各书的 `labs/` 里**：
>
> | 书 | 配套教材 / 来源 | 笔记位置 |
> |---|---|---|
> | `00.9-c-language/`（前置 · C） | **6 本 C 经典**：K&R《C 程序设计语言》、Reek《C 和指针》、《C 专家编程》、Gustedt《Modern C》、王利涛《嵌入式 C 语言自我修养》、《C 陷阱与缺陷》（从 `hft-embedded-linux-study/01-c-language` 整目录迁入，1000 篇 md；越出模块的跨仓引用已改为 GitHub 绝对链接）。STM32 / FreeRTOS / Zephyr 乃至后续 Linux 轨共用的语言前置，故编 00.9 级、排在硬件地基与主线之前 | [00.9-c-language/](00.9-c-language/README.md)（✅ 已写完，迁入） |
> | `00-circuit-analysis/`（硬件地基 · 电路） | **邱关源《电路》第 5 版**（高等教育出版社，18 章） | [00-circuit-analysis/](00-circuit-analysis/README.md)（✅ 已写满：18 章 65 篇，精读写全/浅读概览；[哪些是重点·三档](00-circuit-analysis/README.md#哪些是重点复习优先级按板级用途分三档)） |
> | `00.5-digital-logic/`（硬件地基 · 数电） | **Harris 数字逻辑 / CSAPP Ch4**（从 `hft-embedded-linux-study/00-digital-logic-cpu` 整目录迁入，102 篇 md；跨仓引用已改为 GitHub 绝对链接） | [00.5-digital-logic/](00.5-digital-logic/README.md)（✅ 已写完，迁入） |
> | `00.7-analog-electronics/`（硬件地基 · 模电） | **童诗白、华成英《模拟电子技术基础》第五版**（高等教育出版社，10 章） | [00.7-analog-electronics/](00.7-analog-electronics/README.md)（✅ 已写满：10 章 48 篇，ch06 反馈为够用概览） |
> | `01-stm32/`（裸机 → 库 → HAL） | **《裸机C编程：嵌入式系统C程序设计》**（[美] Stephen Oualline 著，黄俊彬 译，机械工业出版社 2025，ISBN 9787111792017；原书 *Bare Metal C*, No Starch 2022，全 18 章） | [01-stm32/](01-stm32/README.md)（✅ 已写完） |
> | `02-freertos/`（RTOS 第一遍） | **《Mastering the FreeRTOS Real Time Kernel》**（Richard Barry，FreeRTOS 官方书，官网免费 PDF，有社区中译本；纸质备选：野火刘火良《FreeRTOS 内核实现与应用开发实战指南——基于STM32》） | [02-freertos/](02-freertos/README.md)（✅ 已写满：12 章 44 篇，先行讲解——实验未做、实测数据待补） |
> | `03-zephyr/`（工程化第二遍） | **《Zephyr RTOS Embedded C Programming: Using Embedded RTOS POSIX API》**（Andrew Eliasz, Apress 2024，677 页——Zephyr 唯一成体系的专门书；辅以官方文档） | [03-zephyr/](03-zephyr/README.md)（✅ 已写满：12 章 43 篇，先行讲解——API 以官方文档为准绳） |
> | `04-esp32/`（硬件支线） | ESP32 官方应用笔记 + ESP-IDF 文档（Wi-Fi/MQTT/配网/生态） | [04-esp32/](04-esp32/README.md)（🚧 概念地图，未上板；BLE 协议另见 04.5） |
> | `04.5-ble-protocol/`（BLE 专书） | **《低功耗蓝牙开发权威指南》**（Robin Heydon，机械工业出版社 2014）为主线，ESP-IDF 文档补平台实现 | [04.5-ble-protocol/](04.5-ble-protocol/README.md)（🚧 ch01–ch03 已写，ch04–ch15 骨架；ESP32 工程补编与实验保留，未实跑） |
> | `05-pid-control/`（数字控制专书） | **《计算机控制系统（第 3 版）》**（李元春，高等教育出版社 2022，ISBN 9787040578683，10 章）为主线，清华社《计算机控制技术》公开 PDF 核公式 | [05-pid-control/](05-pid-control/README.md)（✅ 已写满：10 章 13 篇合并笔记（51 篇原小节）+ 10 篇章导航；ch01 为概念篇，其余全部为主机侧数值仿真，未上板） |
> | `06-embedded-ide/`（IDE 专题，非书） | 嵌入式常用 IDE 对比与怎么选（CubeIDE / Keil / IAR / SW4STM32 / VS Code / 纯命令行）；《裸机C编程》ch02 整章 + ch01 的 1.2 移入 | [06-embedded-ide/](06-embedded-ide/README.md)（✅ 2026-12-18 从 `01-stm32/` 移出建夹：IDE 配置/下载不属裸机主线） |
> | `07-rt-linux/`（Linux 实时专题） | **Bootlin《Real-Time Linux with PREEMPT_RT》课程大纲**为主线：PREEMPT_RT 原理、硬件/固件限制、cyclictest/timerlat、隔离调优、POSIX RT 编程 | [07-rt-linux/](07-rt-linux/README.md)（✅ 7 章 33 节已写满；实验 ⬜ 未做，树莓派 5） |
>
> 硬件地基三本按 **电路 → 数电 → 模电** 排（电压电流是 0/1 的物理前置，模电是连续信号），
> `01-stm32/` 的篇号 **chNN 与书的章号一一对齐**（ch01–ch18 + 补充篇；例外：ch02 IDE 整章与 ch01 的 1.2 已移至 `06-embedded-ide/`），
> 本篇下面的"学习路线"表按**实验**编号，两者的映射见 `01-stm32/README.md`。
> 预习衔接：`LDD-/09` 学过中断下半部、`10` 章（规划中）Pi 5 裸机
> 会先走一遍"上电 → 启动 → main → 寄存器"，到这里换地址表就是 STM32 本体。

## 这是一条 freestanding 学习路径

C 标准只定义两种执行环境（N1570 §5.1.2p1）：**hosted**（有 OS 托管，`main` 签名固定、
标准库全套保证）和 **freestanding**（实现自己定义启动/入口/终止，标准库只保证 `<stddef.h>`
等一小撮头文件）。本仓库从头到尾都在后者——**编译/链接时不依赖外部托管环境**（入口、启动、
libc 都自己定）。注意这不等于"固件里没有 OS 代码"：第 3、4 站的 FreeRTOS / Zephyr 就是用 C
写的 OS 内核，和芯片驱动、板级配置一起编译进固件烧进 STM32（详见
[00.1「三层关系」](01-stm32/00-mental-model/00.1~00.3-没有操作系统的C语言-操作硬件的三个手段-没有GCC行不行.md#001-没有操作系统的-c-语言freestanding)）。
把硬件地基三本 + 主线四站 + ESP32 支线按"在 freestanding 环境里往上叠了什么"排开，
就是这条路径的主线（硬件地基在外围打底，主线四站是主干）：

| 站 | 目录 | 在 freestanding 之上多了什么 | 入口/启动谁负责 | 学完能回答 |
|---|---|---|---|---|
| 前置 | `00.9-c-language/` | 语法/指针/内存模型/链接——**所有站共用的语言地基**（STM32/FreeRTOS/Zephyr 乃至 Linux 轨都建在 C 上；笔记出自 hosted 语境，概念两边通用） | — | 指针为什么就是地址、`volatile`/对齐/段从哪来 |
| 地基① | `00-circuit-analysis/` | 电压/电流/R/L/C——0/1 之前的物理层 | — | 限流电阻/上拉/退耦电容怎么定、为什么必须共地 |
| 地基② | `00.5-digital-logic/` | 位/门/触发器/存储器/流水线——0/1 怎么算、怎么存 | —（还没有代码） | 寄存器为什么是 32 位、中断为什么要同步 |
| 地基③ | `00.7-analog-electronics/` | 二极管/三极管/运放——连续信号怎么进 ADC、电源怎么稳 | — | 传感器信号怎么调理、LDO 为什么能稳压 |
| 前提 | `01-stm32/00-mental-model` | 还没有代码——先钉住"freestanding 是什么、C 怎么碰硬件" | — | 没 OS 的 C 凭什么能操作寄存器 |
| 第 1 站 | `01-stm32/`（裸机 C，ch01–ch18；ch02 IDE 已移至 `06-embedded-ide/`） | 从零起步：`-nostdlib`、自己写 `Reset_Handler`/向量表/链接脚本，printf 自己 retarget 到 UART | **你自己**（crt0 + 链接脚本） | 上电到 main 之间发生了什么 |
| 第 2 站 | `01-stm32/labs/02-libopencm3`、`03-hal` | 仍是 freestanding，只是寄存器操作交给库；换板子不改业务逻辑 | 还是你（库不改启动） | 裸机寄存器 vs 库 vs HAL 差在哪 |
| 第 3 站 | `02-freertos/` | 叠一个**抢占式调度器**：任务/队列/信号量/中断管理——但内核下面依旧没有 OS | 你的启动代码先跑，再把控制权交给调度器 | 没有 OS 怎么实现"同时"跑多件事 |
| 第 4 站 | `03-zephyr/` | 工程化 RTOS：devicetree + Kconfig + west，把前几站的手工配置变成描述文件 | Zephyr 的启动链（仍是 freestanding） | 量产项目怎么组织一个 freestanding 工程 |
| 硬件支线 | `04-esp32/` | 换一块联网 SoC：Wi-Fi/MQTT/ESP-IDF 生态。**不重学 RTOS**，只补前三站没有的联网层 | ESP-IDF（内置改过的 FreeRTOS） | 概念怎么迁移到另一种芯片，怎么拿来做联网项目 |
| 支线协议 | `04.5-ble-protocol/` | BLE 协议单独成书：分层/GAP/GATT/安全/MTU/应用帧/完整 NimBLE 工程/排错——04-esp32 的 7.2 装不下的纵深 | ESP-IDF 的 Bluetooth 栈（Bluedroid/NimBLE） | BLE 怎么设计、实现、配对、传长数据并排错 |
| 控制专书 | `05-pid-control/` | 第一次正面回答「算出的数据怎么变成对物理世界的稳定控制」：连续 `D(s)` → 差分方程 → 定点 PID | 仍是 freestanding，控制循环由定时器/RTOS 任务保证 `T` | 数字 PID 为什么会有两种写法、抗饱和与显式 `dt` 为什么是正确性要求 |

**为什么用 freestanding 统摄而不是"裸机→RTOS"**：后者只描述了技术栈的堆叠顺序，
freestanding 描述的是**这条路的本质约束**——从第一站到最后一站，"没有宿主 OS 替你准备
运行环境"这个前提一次都没变，变的只是"在这片空地上自己搭到多高"。注意"没有 OS 托管"
说的是**编译/链接的假设**，不是"芯片上没有 OS 代码"——后两站正是在学怎么用 C 源码自己造一个
OS。各部分的职责因此是：
外围三本硬件地基回答**0/1 之前的物理与器件**（电路 → 数电 → 模电），
第 1 站回答**地基怎么打**（C 直接落硬件），第 2 站回答**要不要借轮子**（库/HAL），
第 3 站回答**并发怎么办**（调度器），第 4 站回答**工程怎么规模化**（配置系统），
硬件支线回答**概念怎么迁移到另一种芯片**（ESP32，只补联网生态，不重学 RTOS），
`05-pid-control/` 则回答**算出来的数怎么反过来稳定地作用于物理世界**（数字 PID 与计算机控制）。
概念辨析（freestanding vs hosted、名字为什么叫"自己站着"）在
[00.1](01-stm32/00-mental-model/00.1~00.3-没有操作系统的C语言-操作硬件的三个手段-没有GCC行不行.md#001-没有操作系统的-c-语言freestanding)，别在这里重复。

**和另一条轨的分界**：`LDD-`（Linux 驱动）、TLPI（系统编程）都跑在 **hosted** 环境——
起止由 OS 管、有完整 libc、`file_operations`/`request_irq` 由内核提供。同一个概念
（中断、内存、并发）在两条轨各学一遍：freestanding 这边看"从零自己造"，
hosted 那边看"OS 已经给你造好了、你只要按接口用"。详见文末
「与 LDD- 轨的概念对照（学两遍 = 记两遍）」一节。

## 目录结构

```
00.9-c-language/       前置·C（全轨道共用，编 00.9 级、排在一切之前）：从 HFT 仓迁入的 1000 篇
                      （K&R → C和指针 → C专家编程 → Modern C → 嵌入式C自我修养（GNU C）→ C陷阱与缺陷 6 册）；
                      跨仓链接已改 GitHub 绝对链接
00-circuit-analysis/    硬件地基·电路：邱关源《电路》18 章，✅ 已写满 65 篇（精读 ch01-07/11/17，浅读概览 08-10/12-16/18；三合一为 18 篇合并笔记）
00.5-digital-logic/     硬件地基·数电：从 HFT 仓迁入的 102 篇（CMOS→门→触发器→CPU→Cache），
                      ch01–ch09 + cross_ref/lab_logisim；跨仓链接已改 GitHub 绝对链接
00.7-analog-electronics/ 硬件地基·模电：童诗白《模电》10 章，✅ 已写满 48 篇（ch06 反馈为够用概览；三合一为 14 篇合并笔记）
tools/        工具台：环境自检 / 烧录 / 调试 / 生成新实验（说明见 tools/README.md）
mk/           构建层：一份共享的 CFLAGS/LDFLAGS/规则，各 lab 的 Makefile 缩到 4 行
boards/       板级层：CPU / 内存布局 / OpenOCD 配置 / LED 引脚，换板子只动这里
hardware/     硬件采购：两块板板载资源盘点 + 外设必买/按需买清单（说明见 hardware/README.md）
01-stm32/        《裸机C编程》笔记：章节平铺（00-mental-model → 21-clock-tree + 附录，
                 篇号 = 书章号；00-mental-model 是读书前的三篇前提笔记）
                 补充篇 ch19–ch24：SysTick / FreeRTOS 落点 / 时钟树 / I²C 协议 /
                 UART 板级定位与三协议对比 / CAN 总线与四协议收口（书里没有）
  labs/        实验线：00-toolchain-clang（clang 工具链）→ 01-bare-metal（裸机C，主线）→
                 02-libopencm3（库）→ 03-gpio-blink / 03-hal → 04-uart-printf → 05-exti-button → 06-timer
                 → 07-hello（工具台参考实验：Makefile 只有 4 行的最小可跑工程）
02-freertos/     《Mastering the FreeRTOS Real Time Kernel》笔记：章节平铺（01–12，✅ 已写满 44 篇，三合一为 13 篇合并笔记）
  labs/        FreeRTOS 移植与任务实验 01–04（等裸机三件套通了再进）
03-zephyr/       《Zephyr RTOS Embedded C Programming》(Eliasz) 笔记：章节平铺（01–12，✅ 已写满 43 篇，三合一为 13 篇合并笔记）
  labs/        Zephyr 实验 01–04（第二遍的工程化路线，最后走）
04-esp32/        ESP32 平台支线：概念迁移 + 联网生态（Wi-Fi/MQTT/ESP-IDF），🚧 起步中（概念地图 73 篇，三合一为 20 篇合并笔记；未上板）
                 定位 = STM32 主线的接力，不是重学一遍 RTOS；产出位是下面的实验 2
                 7.2 蓝牙基础已补完整协议骨架 → 完整 BLE 内容在平级的 04.5/
04.5-ble-protocol/ BLE 协议专书：按《低功耗蓝牙开发权威指南》ch01–ch15 重组
                 ch01–ch03 逐节正文已写，ch04–ch15 共 12 章已全部补「本章通讲」X.0
                 原 4.1–4.12 保留为 ESP32 工程补编，labs/01-nimble-peripheral 实验保留
                 与 04-esp32 平级（独立成书），ESP32-C3 真机未跑
05-pid-control/  数字控制专书：李元春《计算机控制系统（第 3 版）》10 章
                 ✅ 已写满 51 篇正文 + 10 篇章导航（ch01–ch10），无 ⬜ 残留；三合一为 13 篇合并笔记
                 主机侧 clang 数值仿真（pid_lab.c~pid_lab8.c），贴完整源码并抽回重编译；无真板实验
06-embedded-ide/ IDE 专题（非书）：常用 IDE 对比与怎么选 + 《裸机C编程》ch02 整章（2.1–2.6）
                 与 ch01 的 1.2，2026-12-18 从 01-stm32/ 移出（IDE 配置/下载不属裸机主线）
07-rt-linux/    Linux 实时专题（非 MCU）：Bootlin PREEMPT_RT 课程为主线，7 章 33 节（11 篇合并笔记）
                 讲完整 Linux 怎么逼近确定性（三板斧/隔离/调优/POSIX RT 编程）
                 与 02/03 的 MCU RTOS 呼应；实验树莓派 5 ⬜ 未做
                 与 hft 仓 05.5/chapter-10-preempt-rt 两篇先行笔记同源（扩充与正式落点）
third_party/  git 子模块：libopencm3（01-stm32/labs/02-libopencm3 用；clone 后先 git submodule update --init）
_refs/        只作参考的上游克隆，不进版本库（如 libopencm3-examples）
```

## 工具台（toolbench）

书 1.2 让装 **System Workbench for STM32** —— 它解决的问题是"新手要同时搞定编译器、
构建系统、烧录器、调试器四件事，任何一环配错都表现为点灯不亮"。这个仓库不要那个
Eclipse 壳，把同一件事拆成三层，每层可单独替换、每步看得见：

```bash
bash tools/env.sh                 # 这台机器现在能不能做嵌入式（8 层逐层真跑一遍）
source tools/env.sh --export      # 工具不在 PATH 上时先做这一步
cd 01-stm32/labs/07-hello && make      # 编译一个最小工程
make flash                        # 插上板子再烧
../../../tools/dbg.sh hello.elf   # 一条命令起 openocd + gdb，退出时自动收摊
tools/newlab.sh 01-stm32/labs/08-uart  # 生成下一个实验的骨架（板级参数自动填好）
```

| 层 | 目录 | 职责 | 变动频率 |
|---|---|---|---|
| 脚本 | `tools/` | 环境自检（`env.sh`，把 1.2 的分层确认表变成可执行脚本）、烧录、调试、生成新实验 | 加工具时 |
| 构建 | `mk/` | 共享的 CFLAGS/LDFLAGS/规则/烧录调试命令 | 改编译选项时 |
| 板级 | `boards/` | CPU、内存布局、OpenOCD 配置、LED 引脚 | 换板子时 |

各 lab 的 Makefile 从此只有四行（声明"我是谁、用什么板子"），
完整说明见 [`tools/README.md`](tools/README.md)，板级字段与新增板子的步骤见
[`boards/README.md`](boards/README.md)。

## 学习路线（书章节 → 实验）

| # | 书主题 | 对应实验 | 状态 |
|---|---|---|---|
| 0 | 工具链（**不用 GCC**：clang + ld.lld + llvm 二进制工具） | 01-stm32/labs/00-toolchain-clang | ✅ 主机侧实测 |
| 1 | 开发环境（烧录链路 + OpenOCD/ST-Link） | 01-stm32/labs/01-bare-metal | ✅ **真机实测（09-26 烧录 + 回读 + gdb 源码级停住）** |
| 2 | 启动文件、向量表、上电到 main | 01-stm32/labs/01-bare-metal | ✅ **真机实测（09-26 向量表/RAM 回读与 ELF 逐字节一致）** |
| 3 | 链接脚本（Flash/RAM 布局） | 01-stm32/labs/01-bare-metal（linker.ld 逐段 + nokeep 反面教材） | ✅ 真机实测（笔记：[11-linker](01-stm32/11-linker/README.md)） |
| 4 | 寄存器与 CMSIS 头（GPIO 点灯） | 01-stm32/labs/03-gpio-blink | ✅ 真机实测（烧录 Verified OK、gdb 单步、portprobe 探针） |
| 5 | 时钟树与 UART | 01-stm32/labs/04-uart-printf | ⬜ 骨架已建（笔记：书 ch09 + 补充 ch21） |
| 6 | 中断与 EXTI | 01-stm32/labs/05-exti-button | ⬜ 骨架已建（笔记：书 ch10 + ch05） |
| 7 | SysTick / 定时器 | 01-stm32/labs/06-timer | ⬜ 骨架已建（笔记：补充 ch19） |
| 8 | FreeRTOS：任务/调度/队列/信号量 | 02-freertos/labs/01–04 | ⬜ 骨架已建（笔记：[02-freertos/ 12 章](02-freertos/README.md) 已写满；裸机前置见 [补充 ch20](01-stm32/20-towards-freertos/README.md)） |
| 轨道二 | 库路线：libopencm3（≠ HAL） | 01-stm32/labs/02-libopencm3 | ✅ 真机首烧通过（09-24） |
| 轨道三 | ST 官方 HAL | 01-stm32/labs/03-hal | ⬜ 骨架已建，库未引入 |

**书的逐章笔记**：`01-stm32/` 已全部按「一小节一笔记」写完 —— **ch01–ch18 + 附录
+ 补充篇 ch19（SysTick/定时器）/ ch20（走向 FreeRTOS）/ ch21（时钟树）**，
每篇带"原书怎么说 / 实测是什么"坑点表与折叠 Q&A。想按书推进就看那个索引，
想按实验推进就看上面这张表。

**第二遍（工程化路线）**：stm32 + freertos 全通后进 `03-zephyr/`——devicetree / Kconfig /
west 与 Linux 机制同源，实验与 02-freertos/ 一一对照，规划见 `03-zephyr/README.md`。

## 面试备战（MCU 物联网岗 · 2026-11）

> 目标岗位画像：小团队机器人/IoT 公司，MCU 固件岗（C + STM32 + UART/RS485/CAN/I2C/SPI +
> MQTT + OTA + 看原理图）。
> 诊断结论：**本仓库笔记能撑「技术深挖」，撑不起「项目故事」**——I2C/SPI/RS485/CAN/MQTT/OTA
> 在笔记里只有提及、没有作品（CAN 的机制笔记见 [ch24](01-stm32/24-can-bus/README.md)，但未上板）。
> 以下按面试必考 5 题补：读什么、买什么、做什么。

### 要读的笔记（按面试题组织）

| 面试题 | 读什么 | 补什么 |
|---|---|---|
| ① I2C/SPI 怎么驱动传感器 | [补充 ch22 I²C 协议](01-stm32/22-i2c-protocol/README.md)（四信号/读写时序/上拉/仲裁，能徒手画一次完整读操作）+ [补充 ch23 三协议对比](01-stm32/23-uart-protocol-comparison/README.md)（同步/异步、CS vs 地址、点对点 vs 总线）+ [03 章寄存器读写](01-stm32/03-embedded-system-programming/README.md) + [06 章指针数组](01-stm32/06-arrays-pointers-strings/README.md) + [04 章位操作](01-stm32/04-numbers-and-bitops/README.md) | SPI **逐拍时序仍待补**（ch23 只做对比，不冒充时序篇）；I²C 真机波形待实验 1 补（ch22 现为规范推演） |
| ② UART/RS485 帧处理、粘包、校验 | [补充 ch23.1 UART 板级定位](01-stm32/23-uart-protocol-comparison/23.1~23.3-UART的板级定位-SPII²CUART三协议浓缩对比-STM32侧的USART.md#231-uart-的板级定位异步点对点与两个例外)（异步/点对点/RS485 变种、逻辑协议 vs 电平标准）+ [ch23.3 STM32 侧 USART](01-stm32/23-uart-protocol-comparison/23.1~23.3-UART的板级定位-SPII²CUART三协议浓缩对比-STM32侧的USART.md#233-stm32-侧的-usart协议--外设--引脚三层与硬件自动组帧)（协议/外设/引脚三层、两个 RCC、硬件组帧）+ [09 章串口](01-stm32/09-uart-serial/README.md) + [10 章中断](01-stm32/10-interrupts/README.md) + [freertos 04 队列](02-freertos/04-queue-management/README.md)（ISR 收字节→队列→任务解包 = 标准答案） | RS485 话术骨架：**UART + DE/RE 方向切换 + 差分总线 + Modbus 帧（地址/功能码/数据/CRC16）**；粘包答「超时断帧或帧头+长度」；UART 起始位 ≠ 握手、原生无 ACK，确认在线靠应用层（ch23.1 Q4）；TX/RX 交叉接+共地、USART 两个 RCC 跨 APB1/APB2；距离/速率只有量级、未实测 |
| ③ 看原理图、万用表排错 | 笔记帮不了，动手活 | 实验 0 攒真实排错故事 |
| ④ OTA 升级、断电保护 | [11 章链接器](01-stm32/11-linker/README.md)（双分区跳转全靠链接脚本）+ [zephyr 06 文件系统](03-zephyr/06-filesystems/README.md)（掉电安全/磨损均衡） | 话术骨架：Bootloader + A/B 双分区 → 下载到备用区 → CRC 校验 → **标志位最后写**（任何时刻断电都回得去） |
| ⑤ MQTT 上云、断线重连 | [zephyr 08 网络](03-zephyr/08-networking/README.md) + [12 WiFi](03-zephyr/12-wifi/README.md) + [freertos 09 通知](02-freertos/09-task-notifications/README.md) | 背五个词：Broker/Pub/Sub/QoS/KeepAlive；重连答「KeepAlive 超时 + 指数退避 + 重订阅 + QoS1 补发」 |
| 通用打底 | [19 章 SysTick/定时器](01-stm32/19-systick-and-timer/README.md)（PWM = 电机控制入场券）+ [freertos 03 任务调度](02-freertos/03-task-management/README.md) + [21 章时钟树](01-stm32/21-clock-tree/README.md) | — |
| CAN（岗画像专列） | [补充 ch24 CAN 总线](01-stm32/24-can-bus/README.md)（差分/终端电阻/报文 ID 仲裁/CRC/错误帧/Bus Off）+ [24.4 四协议对比表](01-stm32/24-can-bus/24.1~24.4-CAN的定位与物理层-报文ID与仲裁-错误检测与容错-SPII²CUARTCAN四协议对比.md#244-spi--i²c--uart--can-四协议对比表) | 话术骨架：**多主机 + 报文 ID 仲裁（ID 小优先、非破坏性）+ 差分抗共模 + 五重检错/自动重传/Bus Off**；ID 不是设备地址；F407 板载 TJA1050 可做双节点，**未实测** |

### 要买什么（已按 [hardware/README.md](hardware/README.md) 修正）

**F407 探索者板载已经有 MPU6050 / 24C02（I2C）、SP3485（RS485）、TJA1050（CAN）——
传感器和总线硬件都不用买。** 真正缺的只有：

| 买什么 | 参考价 | 用途 |
|---|---|---|
| ESP32-C3 开发板（Type-C） | ¥20–35 | 实验 2 的 MQTT 主角，自带 WiFi + USB 串口 |
| 杜邦线 + 面包板 + 克隆 ST-Link + 逻辑分析仪 | ≈¥55–100 | hardware 必买四件，**若还没买则优先**，逻辑分析仪是调 I2C 时序的唯一现实手段 |
| 万用表入门款 | ¥30–60 | 可选，题 3 道具（初期 gdb `mdw` 读寄存器能顶） |

### 要做的实验

| # | 内容 | 时间 | 对应题 |
|---|---|---|---|
| 0 | 万用表 + 原理图热身：找 NUCLEO 原理图定位 USART2/I2C 引脚，量通断，**故意制造一次 SDA 断开故障**记录排查过程 | 半天 | ③ |
| 1 | **I2C 传感器采集**：day1 扫地址 → day2 读数据串口打印 → day3 自定义帧（帧头+长度+CRC8）→ day4 改中断收 + FreeRTOS 队列解耦。两条路线任选：**F407 板载 MPU6050**（零采购）或 F103 + 另购 AHT20（¥10） | 3–5 天 | ①② |
| 2 | **ESP32-C3 MQTT 上云**：连公共 broker（如 broker.emqx.io）发数据 → 拔路由器练断线重连（指数退避 + 重订阅 + QoS1 补发，留日志截图）→ 进阶：F103/F407 经 UART 发帧给 ESP32 上云，串成「采集→传输→上云」完整项目故事 | 2–3 天 | ⑤ |
| 3 | RS485 + OTA 话术腹稿各 200 字讲两遍；RS485 想真做可用 F407 板载 SP3485（需对端节点） | 0–1 天 | ②④ |

时间预算：等快递期间读笔记（2–3 天）→ 实验 0→1→2（5–8 天）→ 面试前一天把项目串成
3 分钟陈述。**总计约 1.5–2 周**，产出 = 简历上一行「STM32 传感器采集 + UART 帧协议 +
ESP32 MQTT 上云（I2C/UART/中断/FreeRTOS）」。

## 与 LDD- 轨的概念对照（学两遍 = 记两遍）

| 概念 | Linux 轨（LDD-） | MCU 轨（本仓库） |
|---|---|---|
| 设备访问 | `/dev` 节点 + file_operations | 直接 MMIO 寄存器 |
| 中断 | request_irq + 下半部 | NVIC + EXTI + ISR（自身就是"上半部"，慢活用 RTOS 任务） |
| 内存 | kmalloc/vmalloc | 静态分配 + 链接脚本定死 |
| printf | 用户态 libc | 自己移植 UART retarget |

## 硬件

- 外设该买什么、别买什么：见 [`hardware/README.md`](hardware/README.md)
- 板卡实物标注图（①–⑪ 编号：GPIO / 内存 / 时钟 / 调试口 / 排针各在哪）：见 [`hardware/README.md`](hardware/README.md)；按主题反查该看哪篇笔记见 [`01-stm32/README.md`](01-stm32/README.md)
  （必买只有四件：杜邦线 / 面包板 / 克隆版 ST-Link V2 / 8 通道逻辑分析仪，合计 ≈¥55–100；
  F407 探索者板载已覆盖 I2C / SPI / ADC / CAN / RS485 / 以太网 / USB / 音频 / RTC）
- 板 1（已到手）：**NUCLEO-F103RB**（ST 官方 Nucleo-64）
  - 板载 ST-Link/V2-1（macOS 免驱可直接用 openocd），用户 LED = **PA5**（LD2），
    128K Flash / 20K RAM，`_stack` = 0x20005000
  - 是 `01-stm32/labs/02-libopencm3` 的默认配置（`DEVICE=stm32f103rb`，无需覆盖）
- 板 2（正点原子 **F407 探索者**，STM32F407ZGT6）
  - 168MHz / Cortex-M4F（带 FPU）/ 1MB Flash / 192KB RAM；LED0 = **PF9**、LED1 = PF10（低电平点亮）
  - 板载 **TJA1050 CAN 收发器**——[补充 ch24 CAN](01-stm32/24-can-bus/README.md) 的真机落点（需双节点 + 两端各 120 Ω，未做）
  - 接入步骤：① 库要重编家族 `make -C third_party/libopencm3 TARGETS=stm32/f4`；
    ② 工程 `make DEVICE=stm32f407zg`（genlink 生成对应 ld，ROM 1M / RAM 128K+64K CCM）；
    ③ main.c 的 LED 从 PA5 改成 PF9；④ F407 上电默认 HSI 16MHz，点灯够用，
    要跑满 168MHz 需配 PLL（libopencm3 的 `rcc_clock_setup_pll`）
  - 调试走 SWD 排针 + 外接 ST-Link（`openocd/generic-stlink-f103.cfg` 的思路同款，
    target 换 `stm32f4x.cfg`）
- 调试：ST-Link V2
  - OpenOCD 已装（xpack 0.12.0 darwin-arm64 原生构建，2.3 MB），脚本根在
    `~/.local/xpack-openocd-0.12.0-7/openocd/scripts`
  - 烧录配置两份：`01-stm32/labs/02-libopencm3/openocd/f103rb.cfg`（NUCLEO 板载 ST-Link）、
    `01-stm32/labs/02-libopencm3/openocd/generic-stlink-f103.cfg`（外接 ST-Link + 裸板）
- 交叉链（两条，按 lab 选）：
  - **不用装 GCC 的一条**（01-stm32/labs/00–01）：Mac 端实测走 micromamba `cdev` 里的
    clang 23.1.0 + ld.lld 23.1.0 + llvm-objcopy/objdump/readelf，全程 `-nostdlib`，
    产出 296 字节可烧写镜像。踩过的坑见 `01-stm32/labs/00-toolchain-clang/README.md`
  - **GNU 一条**（01-stm32/labs/02-libopencm3 及以后用库的场合）：Arm GNU Toolchain 14.2.Rel1
    （darwin-arm64 官方包，装在 `~/.local/arm-gnu-toolchain-14.2.rel1-darwin-arm64-arm-none-eabi/`），
    libopencm3 的官方目标就是它
    - 本机没有 WSL / apt / docker，conda-forge 也没有 arm-none-eabi →
      只能"官方 tar 包 + 家目录"，不碰 `/opt`、`/usr/local`
    - `/usr/bin/python3` 会弹 Xcode 许可协议，genlink.py 需要 PATH 里有能用的 python3
  - **工具在哪不写死**：`bash tools/env.sh` 会翻 micromamba / Homebrew / `~/.local` /
    Windows 的 `Program Files` 等位置并报告结果（Windows 实测走 `C:\Program Files\LLVM`，
    clang 22.1.8）。Makefile 侧不做路径搜索，契约是"PATH 里有什么就用什么"

## 纪律（沿用 LDD- 惯例）

- 每个实验必须真机跑通再写笔记，实测输出贴进对应 README
- **笔记进书目录根（章节平铺），实验进 `labs/`；lab README 只写实验指南**（文件/构建/实测输出/坑点）+
  笔记落点索引；概念性内容不堆在 lab README 里（2026-10-11 起，
  00-toolchain-clang 已按此瘦身）
- 坑点记录进各 lab README，"原书怎么说 / 实际是什么"分开写
- 工具链/库这类"环境事实"写进本文件，避免每个 lab 重复踩
- GPL 只在内核语境存在；MCU 裸机无许可证负担（FreeRTOS 是 MIT，libopencm3 是 LGPL-3.0
  / GPL-3.0——**静态链接它会带上 LGPL 的义务**，做产品前要单独评估）
