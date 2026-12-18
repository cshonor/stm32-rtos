# 嵌入式 IDE 专题 —— 有哪些、怎么选、背后是什么

> **这个文件夹是什么**：《裸机C编程》第 2 章「集成开发环境介绍」整章（2.1–2.6）＋ 第 1 章的
> [1.2 下载 STM32 系统工作台](1.2-下载STM32系统工作台.md)，2026-12-18 从 `01-stm32/` 移出——
> **IDE 的下载与配置是工具话题，不属于裸机编程主线**。
> 篇号保留原书编号（1.2 / 2.1–2.6），方便对照原书页码；书本身的裸机内容仍在
> [01-stm32/](../01-stm32/README.md)。
> 对应实验：`01-stm32/labs/01-bare-metal/`（真机跑通：烧录 → 回读 → gdb 源码级停住，2026-09-26）

## 嵌入式常用 IDE 有哪些（2026-12 核实的现状）

| IDE | 费用 | 底层编译器 | 调试链路 | 一句话定位 | 本仓立场 |
|---|---|---|---|---|---|
| STM32CubeIDE | 免费（ST 官方） | ARM GCC | GDB + ST-Link | Eclipse 系，集成 CubeMX 图形化引脚/时钟配置；另有 VS Code 扩展 | 想要图形界面就用它，**别用 SW4STM32** |
| Keil MDK（μVision / Keil Studio） | Community 版免费（限非商用）；商用订阅制（2026-10 官网：Essential CHF 82.39/月、Professional CHF 165.60/月） | Arm Compiler，可换 GCC | 自家调试器 + ULINK/ST-Link/J-Link | 国内教程与老工程里最常见 | 看得懂别人的工程即可，不依赖 |
| IAR EWARM | 商业（报价制，14 天试用） | IAR 自家编译器 | C-SPY | 车规/工控常见 | 同上 |
| System Workbench（SW4STM32） | 免费但**已停止维护** | GCC | OpenOCD | 书（2022 版）演示用的就是它 | 不装，理由见 [1.2](1.2-下载STM32系统工作台.md) |
| VS Code + 插件（Cortex-Debug / Embedded IDE / PlatformIO） | 免费开源 | 自选 GCC / clang | Cortex-Debug → OpenOCD/pyOCD | 编辑器体验最好，链路要自己拼 | 想用可以，底层就是 [2.2](2.2-IDE为我们做了什么.md) 那三条链 |
| **纯命令行**（make + openocd + gdb） | 免费 | Arm GNU Toolchain 或 clang + ld.lld | openocd(server) + gdb(client) | 「不用 IDE」也是一个选项——**本仓路线** | ✅ 全部实验走这条 |

## 怎么选（结论先行）

1. **学习 / 个人项目**：STM32CubeIDE 或纯命令行二选一。想搞懂原理选后者——
   IDE 能干的事命令行全能干，反过来不成立（[2.2](2.2-IDE为我们做了什么.md)）。
2. **公司用什么就用什么**（老工程 Keil/IAR 居多），但记住：换 IDE 只换按钮位置，
   构建/烧录/调试三条链路不变。
3. **两个「别」**：别装 SW4STM32（停更多年）；别为了学 STM32 买 Keil 商业授权
   （Community 版学习够用，且本仓路线根本不经过它）。

## 本文件夹的笔记

| 文件 | 原书位置 | 内容 |
|---|---|---|
| [1.2 下载 STM32 系统工作台](1.2-下载STM32系统工作台.md) | 第 1 章 p4 | SW4STM32 已停更；换成 clang + make + openocd 命令行三件套，免 sudo 全放家目录 |
| [2.1 使用 STM32 的 System Workbench](2.1-使用STM32的System-Workbench.md) | 第 2 章 p16–24 | 菜单路径会过时，「建工程 / Build / Debug」三个动作永不过时；命令行等价物 |
| [2.2 IDE 为我们做了什么](2.2-IDE为我们做了什么.md) ⭐ | p24 | **本文件夹最值钱的一篇**：IDE 是构建/烧录/调试三条命令行链路的按钮壳；`.bin` 烧录、`.elf` 调试别混用 |
| [2.3 导入本书的编程示例](2.3-导入本书的编程示例.md) | p25 | 别人的工程是为别人的板子写的：F0→F1 照抄会「编译烧录全过、板子毫无反应」 |
| [2.4 总结](2.4-总结.md) | p25 | 一章收束：真正的资产是源文件＋Makefile＋链接脚本＋`.elf`，IDE 私有工程文件换家就废 |
| [2.5 编程问题](2.5-编程问题.md) | p26 | 五道实测自测题（三条最简命令、`init mode failed` 排查顺序等） |
| [2.6 其他问题](2.6-其他问题.md) | p26 | 要不要装 CubeIDE、硬件断点为什么只有 6 个、链接脚本哪四类段必需 |

## 板卡实物对照：IDE 的按钮落在板子哪儿

![NUCLEO-F103RB 板卡标注：①–⑪ 编号，右侧是完整图例](../hardware/figures/nucleo-f103rb-board-annotated.jpg)

> 同一张板卡实物图按「本节涉及板上哪个位置」放进多篇笔记：上半是 ST-LINK/V2-1 调试器，
> 下半是目标板；红色编号对应右侧图例，橙色虚线框圈住用户 LED。**图就直接在这篇笔记里，已经显示在上面，不用点开**；
> 看不清就把页面放大。上面那行 `![...](...)` 只是告诉阅读器去哪儿找这张图，不是要跳转的链接。

**本节对应：① / ③ / ②** —— IDE 点 Build/Debug 时，命令走 ① CN1 → ③ U2 → SWD 才到目标芯片；② LD1 闪表示正在传数据。

## 一句话总结

**IDE = 构建 + 烧录 + 调试 三条链路的按钮壳。** 三条链路各自的边界很清晰：

```
构建：.c/.S/.ld  →  make  →  .elf（调试用）+ .bin（烧录用）
烧录：.bin + 地址 →  openocd  →  Flash 里的字节
调试：.elf + 目标 →  openocd(server) + gdb(client)  →  断点/单步/变量
```

## 与书的差异

| 书 | 我 |
|---|---|
| System Workbench for STM32（SW4STM32） | **已停止维护**，不装。用 openocd + gdb 等价替代 |
| 板子 NUCLEO-F030R8（Cortex-M0） | NUCLEO-F103RB（Cortex-M3），**GPIO 寄存器模型不同**（见 [2.3](2.3-导入本书的编程示例.md)） |
| 导入配套工程 | 自己手写启动文件/链接脚本/Makefile，写完再对照 |
| 调试用 IDE 图形界面 | gdb + openocd，**同样源码级**（实测停在 `main.c:38`） |

## 读完这个文件夹你应该能回答

- IDE 的 Debug 按钮按下后起了几个进程？跨几台设备？
- 为什么烧录用 `.bin`、调试用 `.elf`？
- `Error: init mode failed` 该按什么顺序排查？
- 296 字节的镜像为什么要擦 1 KiB？
- Cortex-M3 为什么只有 6 个硬件断点？
- CubeIDE / Keil / IAR / VS Code / 纯命令行，各自的费用和底层链路是什么？

## 前置 / 后续

- 前置：[《裸机C编程》第 1 章 Hello World](../01-stm32/01-hello-world/README.md)——四步编译流程
- 后续：[《裸机C编程》第 3 章 嵌入式系统编程](../01-stm32/03-embedded-system-programming/README.md)——真正上板子
- 工具台：[tools/](../tools/README.md)——本仓命令行三链路的脚本实现（`flash.sh` / `dbg.sh` / `newlab.sh`）
