# ch03 · 硬件与固件的实时限制 —— 章节导航

> Bootlin 课程 Day 1 Afternoon · Lecture「Hardware configuration and limitations for Real-Time」。
> 核心观点：内核改得再好，硬件与固件决定了延迟的**下限**。

## 本章讲什么

**软件调优够不着的三层延迟：固件黑洞（SMI/TrustZone/PSCI）、电源管理（频率/C-state）、
DMA 与 cache 一致性。** 本章回答「为什么同一套调优在这块板上 50μs、那块板上 500μs」。

## 只看这一页（速览）

**主线一句话**：先量硬件的下限（hwlatdetect），再谈软件的上限。

| 小节 | 一句话结论 |
|---|---|
| 3.1 固件黑洞 | SMI/TrustZone/PSCI 对 OS 完全隐形，一次偷走数百 μs～ms；`hwlatdetect` 专抓 |
| 3.2 电源管理的代价 | 锁 `performance` governor、禁深 C-state——拿电耗换确定性 |
| 3.3 DMA 与 cache | DMA 不打断 CPU，但 cache 维护/总线争用会；热路径优先一致性 DMA ring |

**本章最容易踩的坑**

- 延迟毛刺全怪内核——固件黑洞查不到堆栈，先跑 `hwlatdetect` 排除（3.1）
- 锁了 performance 就以为完事——C-state 是独立延迟源，要单独禁（3.2）
- 把 x86 C6 的数字套到 ARM——WFI 进出接近免费，别误伤（3.2）
- 以为「DMA 不打断 CPU = 无延迟影响」——影响转移到 cache 维护与总线争用（3.3）

## 小节清单

| 小节 | 标题 | 笔记 |
|---|---|---|
| 3.1 | 固件：OS 看不见的黑洞 | [3.1](3.1~3.3-固件黑洞SMI与TrustZone-电源管理的代价-DMA与cache一致性.md#31-固件os-看不见的黑洞) |
| 3.2 | 电源管理的代价：频率与睡眠 | [3.2](3.1~3.3-固件黑洞SMI与TrustZone-电源管理的代价-DMA与cache一致性.md#32-电源管理的代价频率与睡眠) |
| 3.3 | DMA 与 cache 一致性 | [3.3](3.1~3.3-固件黑洞SMI与TrustZone-电源管理的代价-DMA与cache一致性.md#33-dma-与-cache-一致性) |

## 读完本章你应该能回答

- `hwlatdetect` 报 143μs 意味着什么？下一步查什么？
- 为什么锁 `performance` 之后还要单独处理 C-state？ARM 上对应什么？
- 一致性 DMA 和流式 DMA 的延迟成本分别在哪？热路径选哪个？

## 前置 / 后续

- **前置**：[ch02](../02-preempt-rt/README.md)（知道内核改了什么，才知道什么改不了）
- **后续**：[ch04 基准工具](../04-rt-benchmark/README.md)（`hwlatdetect` 属测量工具家族）
  → [ch05 调优](../05-rt-tuning/README.md)（3.2 的关闭动作进调优清单）

## 本章技术债（诚实记录）

| 债 | 为什么现在不还 |
|---|---|
| 树莓派 5 的 `hwlatdetect` / C-state 实测数据 | 实验未做；Pi 5 无 x86 式 SMI，ARM 侧表现待真机验证后回填 |
| TrustZone/TF-A 固件延迟的具体数字 | 平台相关，无真机不测；方法论（3.1）已给出 |
