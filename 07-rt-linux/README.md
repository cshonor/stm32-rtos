# 07-rt-linux —— Real-Time Linux（PREEMPT_RT）笔记

> **主线：Bootlin《Real-Time Linux with PREEMPT_RT》培训课程大纲**（官方免费公开 slides + labs），
> 按仓内惯例拆成 7 章逐节笔记。Linux 侧的「实时」与 02-freertos / 03-zephyr 的 MCU RTOS 呼应：
> 前三本书回答「没有 OS / 小型 OS 怎么保证实时」，本书回答「**完整 Linux 怎么逼近确定性**」。
>
> 状态：✅ **7 章全部写完**（11 篇三合一合并笔记，33 个小节）。
> ⚠ 本书讲 Linux 内核与用户态，**不是 MCU 内容**；与 hft 仓 `05.5-modern-kernel/chapter-10-preempt-rt/`
> 的两篇先行笔记同源（本书是它们的扩充与正式落点，hft 那两篇保留原位不动）。
> 实验（PREEMPT_RT 内核构建、cyclictest 实测、延迟归因）见 [labs/](labs/README.md)，
> **目标平台树莓派 5（Debian，aarch64），尚未上机，实测数据待实验落地后补**。
> 代码自测凡在 macOS 主机侧 clang 编译真跑的均已标注；涉及内核接口（threadirqs/cyclictest）的标注「需 Linux」。

## 配套教材

| 项 | 内容 |
|---|---|
| 主线 | **Bootlin《Real-Time Linux with PREEMPT_RT》**培训（2 天 / 线上 3×4 小时，讲师 Maxime Chevallier）。官方材料全部开源：[slides 与 labs](https://bootlin.com/doc/training/preempt-rt/) |
| 官方大纲 | [preempt-rt-agenda.pdf](https://bootlin.com/doc/training/preempt-rt/preempt-rt-agenda.pdf)（本书章序即按此大纲组织） |
| 内核文档 | [kernel.org PREEMPT_RT](https://docs.kernel.org/)、`Documentation/trace/osnoise-tracer.rst`（timerlat/osnoise） |
| 参考工具 | [rt-tests](https://git.kernel.org/pub/scm/utils/rt-tests/rt-tests.git)（cyclictest 等）、stress-ng、ftrace/kernelshark、LTTng |
| 平台 | Bootlin 实验板 STM32MP157-DK；本仓实验改用树莓派 5 |

## 章节导航（按 Bootlin 课程大纲）

| 章 | 主题 | 章导航 | 小节 | 对应实验 |
|---|---|---|---|---|
| ch01 | 实时行为与确定性 | [01-rt-fundamentals](01-rt-fundamentals/README.md) | ✅ 4 篇 | 概念篇 |
| ch02 | PREEMPT_RT 补丁 | [02-preempt-rt](02-preempt-rt/README.md) | ✅ 6 篇 | [01-build-rt-kernel](labs/README.md) |
| ch03 | 硬件与固件的实时限制 | [03-rt-hardware](03-rt-hardware/README.md) | ✅ 3 篇 | 贯穿（hwlatdetect） |
| ch04 | 基准、压测与分析工具 | [04-rt-benchmark](04-rt-benchmark/README.md) | ✅ 5 篇 | [02-cyclictest-bench](labs/README.md) |
| ch05 | 内核设施与系统调优 | [05-rt-tuning](05-rt-tuning/README.md) | ✅ 6 篇 | 贯穿（调优清单） |
| ch06 | 实时应用编程模式 | [06-rt-app-patterns](06-rt-app-patterns/README.md) | ✅ 6 篇 | 主机侧可跑（6.3/6.6） |
| ch07 | 调试实战：把应用调成确定性 | [07-rt-debugging](07-rt-debugging/README.md) | ✅ 3 篇 | [03-debug-latency](labs/README.md) |

## 只看这一页（全书主线）

1. **实时 ≠ 快，实时 = 有界**（ch01）：关心的是最坏情况延迟，不是平均值；核心敌人是优先级反转和一切「不可抢占区间」。
2. **PREEMPT_RT 三板斧**（ch02）：自旋锁变可睡眠 `rt_mutex`（带优先级继承）、中断线程化、全抢占——把内核里所有「长不可抢占区」拆掉。v6.12 起 x86/arm64/riscv 已主线合入。
3. **内核之外还有延迟源**（ch03）：固件（SMI/TrustZone）、CPU 频率/睡眠状态、DMA——硬件决定了延迟的下限。
4. **先测，再调**（ch04）：`cyclictest` 量延迟、`stress-ng` 施压、`timerlat` tracer 归因（硬件/中断/线程三层分解）。
5. **调优三件套**（ch05）：`isolcpus` + `nohz_full` + `rcu_nocbs` 隔离核，`SCHED_FIFO`/`DEADLINE` 定优先级，IRQ 绑核。
6. **应用侧纪律**（ch06）：`mlockall` 锁内存、栈预 fault、互斥锁开 `PTHREAD_PRIO_INHERIT`、周期任务用绝对截止时间（防漂移）、RT 路径不碰 malloc/IO。
7. **出毛刺怎么查**（ch07）：从 cyclictest 毛刺 → timerlat/osnoise 归因 → 修复 → 复测的闭环。

## 目录

```text
07-rt-linux/
  README.md                 本书索引（本文件）
  01-rt-fundamentals/       ch01 实时与确定性（1.1~1.4）
  02-preempt-rt/            ch02 PREEMPT_RT 补丁（2.1~2.6）
  03-rt-hardware/           ch03 硬件与固件限制（3.1~3.3）
  04-rt-benchmark/          ch04 基准与分析工具（4.1~4.5）
  05-rt-tuning/             ch05 内核与系统调优（5.1~5.6）
  06-rt-app-patterns/       ch06 实时应用编程模式（6.1~6.6）
  07-rt-debugging/          ch07 调试实战（7.1~7.3）
  labs/                     实验（README 规划，树莓派 5，未做）
```
