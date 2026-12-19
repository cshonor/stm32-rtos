# ch01 · 导论 —— 章节导航

> 书第 1 章 · 对应实验：贯穿（首个实验 [`03-zephyr/labs/01-hello`](../labs/01-hello/README.md)（⬜ 骨架已建））
> 章导航：本篇

## 本章讲什么

**Zephyr 是什么、从哪来、为什么和 FreeRTOS 不是同一类东西。**
FreeRTOS 是"一个内核"（调度 + IPC，其他自己搭）；
Zephyr 是"一个平台"——内核 + 驱动模型 + 协议栈 + 文件系统 + 构建系统，
更像 MCU 上的"小 Linux"。这个定位差异决定了两条轨的学习方法不同：
FreeRTOS 学**机制**，Zephyr 学**机制 + 框架的使用方式**。

血统事实：Zephyr 源自 Wind River 的 Rocket OS，2016 年交给 Linux 基金会托管
（Apache 2.0），Nordic / NXP / Intel 等是主力贡献者。

## 只看这一页（速览）

**主线一句话**：本章解决"Zephyr 到底是什么、凭什么信它"——先查户口（家谱与许可证），再定位置（平台比内核多出的四层），最后回答平台化的招牌承诺"换板不改应用"靠什么机制成立、边界在哪。

| 小节 | 一句话结论 |
|---|---|
| 1.1 | Zephyr = Wind River Rocket 的开源转身，Linux 基金会 TSC 托管 + Apache 2.0，做产品几乎可闭眼用 |
| 1.2 | Zephyr 比 FreeRTOS 多出构建系统/驱动模型/协议栈/子系统四层；集成方向相反——你的应用挂进它的构建 |
| 1.3 | 应用只引用 devicetree 别名，硬件差异由 arch/SoC/board 三层吸收；但抽象消灭不了"能力层"差异 |

本章最容易踩的坑：

- 以为 Zephyr 全家桶全可闭眼商用：本体全 Apache 2.0，但可选模块各有许可证，选型要看一眼模块 LICENSE（1.1 Q2）
- 想把 Zephyr 内核单独剥出来当调度器用：内核与 Kconfig/devicetree/驱动模型咬死，请直接用 FreeRTOS（1.2 Q1）
- 以为板子"在支持列表里 = 全功能"：支持是厂商/社区贡献的，冷门板可能缺驱动，先查官方 peripheral 支持表（1.3 Q2）
- 自制板以为要大动干戈：原型期用 overlay 就近改一块现成板子的 dts 即可（1.3 Q1）

## API 速查卡

| API / 命令 / 配置项 | 一句话作用 | 易错点 |
|---|---|---|
| west 模块（modules，1.1） | TF-M、LittleFS 等外挂组件包挂进源码树的机制 | 可选模块各有许可证，选型看一眼模块 LICENSE |
| `device_get_binding`（1.2） | Zephyr 统一驱动模型的设备获取 API | 它是"平台层"产物，FreeRTOS 里没有对应物 |
| `west build -b <板名> app`（1.3） | 构建；换板只换 `-b` 参数 | 板名拼错直接配置失败，先去官方板卡页抄全名 |
| `DT_ALIAS(led0)`（1.3） | 取 devicetree 别名的节点 ID | 板级 dts 没定义该别名，编译期就报错 |
| `GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios)`（1.3） | 把别名变成可用的 gpio_dt_spec | 应用只引用逻辑名，别在代码里写死引脚 |
| `gpio_pin_set_dt()`（1.3） | 统一 GPIO 操作入口，底下自动走各家驱动 | 用前先 `gpio_pin_configure_dt` 配好方向 |
| `app.overlay`（1.3） | 应用层 dts 补丁，不动板级文件改硬件 | 原型期替代 fork 板级 dts；正式移植再写 board 目录 |

## 小节清单

| 小节 | 标题 | 笔记 |
|---|---|---|
| 1.1 | Zephyr 家谱：Wind River → Linux 基金会，许可证与生态 | [1.1-Zephyr家谱](1.1~1.3-Zephyr家谱-内核vs平台-支持的板卡与架构.md#11-zephyr-家谱wind-river--linux-基金会许可证与生态) ✅ |
| 1.2 | "内核" vs "平台"：Zephyr 与 FreeRTOS 的定位对照 | [1.2-内核vs平台](1.1~1.3-Zephyr家谱-内核vs平台-支持的板卡与架构.md#12-内核-vs-平台zephyr-与-freertos-的定位对照) ✅ |
| 1.3 | 支持的板卡与架构：为什么"换板不改应用"是设计目标 | [1.3-板卡与架构](1.1~1.3-Zephyr家谱-内核vs平台-支持的板卡与架构.md#13-支持的板卡与架构为什么换板不改应用是设计目标) ✅ |

## 读完本章你应该能回答

- Zephyr 的许可证是什么？和 libopencm3 的 LGPL 比，对产品意味着什么？
- "平台"比"内核"多出来的四层分别是什么？
- 为什么 Nordic 的 nRF 系列全家用 Zephyr（nRF Connect SDK）？

## 前置 / 后续

- **前置**：无（全书的入口）
- **后续**：[ch02 RTOS 基础复习](../02-rtos-fundamentals/README.md)

## 本章技术债（诚实记录）

| 债 | 为什么现在不还 |
|---|---|
| 无实测输出 | 实验 01 未做（west 环境未建）；本篇为背景与定位，不依赖实验 |
