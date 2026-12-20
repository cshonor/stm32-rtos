# ch02 · PREEMPT_RT 补丁 —— 章节导航

> Bootlin 课程 Day 1 Morning · Lecture 2「The PREEMPT_RT patch」+ Lab。
> 全书技术核心：补丁到底改了什么、为什么这些改动换来确定性。
> 对应实验：[`labs/01-build-rt-kernel`](../labs/README.md)（⬜ 未做）

## 本章讲什么

**PREEMPT_RT 的三板斧——自旋锁变可睡眠 rt_mutex（带 PI）、中断线程化、全抢占——
把内核里所有「长不可抢占区间」逐段拆掉。** 本章讲清三板斧的机制与代价、
20 年主线化长跑（v6.12 起 `CONFIG_PREEMPT_RT` 即可），以及怎么自己编一个 RT 内核。

## 只看这一页（速览）

**主线一句话**：把内核里「不可抢占」的存量全部消灭，最坏情况延迟才变得可证明。

| 小节 | 一句话结论 |
|---|---|
| 2.1 历史与主线化 | 2004 年 Ingo Molnár 发起，2024 年 v6.12 主线全合入（x86/arm64/riscv），「打补丁」成历史 |
| 2.2 主线已有的实时改进 | hrtimers/NO_HZ/generic mutex/FUTEX_PI/抢占模型全是 RT 项目回流 |
| 2.3 中断线程化 | IRQ 变 `irq/N-xxx` 线程（默认 FIFO:50），RT 线程可以抢中断；`threadirqs` 是体验版 |
| 2.4 睡眠自旋锁与 rt_mutex | `spin_lock` 变可睡眠带 PI 的 rt_mutex；`raw_spinlock_t` 只留调度器命根子 |
| 2.5 抢占模型谱系 | NONE → VOLUNTARY → PREEMPT →（LAZY）→ **RT**；每升一档拿吞吐换有界 |
| 2.6 构建 RT 内核 | v6.12+ 只勾 `CONFIG_PREEMPT_RT`；树莓派 5 用主线 defconfig |

**本章最容易踩的坑**

- 拿旧教程去下 rt patch——v6.12+ 主流架构已在主线，勾选项即可（2.1/2.6）
- 把 PREEMPT（全抢占）当 RT——PREEMPT 里 spinlock 仍是硬自旋，最坏情况不可证（2.5）
- 以为 RT 内核没有 spinlock 了——`raw_spinlock_t` 还在，调度器/时钟全靠它（2.4）
- IRQ 线程默认 FIFO:50 与 RT 线程抢同一优先级空间——必须规划（2.3/5.2/5.3）

## API / 机制速查卡

| 机制 | 一句话作用 | 易错点 |
|---|---|---|
| `rt_mutex`（内核） | RT 下 spinlock 的实体：可睡眠 + PI | 硬中断上下文不可用（IRQ 已线程化） |
| `raw_spinlock_t` | 保持传统自旋 + 关抢占 | 只给调度器/时钟等真原子场景 |
| `request_threaded_irq()` | 把 IRQ handler 拆成「敲门 + 线程干活」 | RT 下所有驱动 IRQ 都被强制线程化 |
| `threadirqs`（boot 参数） | 普通内核强制 IRQ 线程化 | 只是体验版：自旋锁仍是硬自旋 |
| `CONFIG_PREEMPT_RT` | v6.12+ 主线开关 | 与 KASAN 不兼容（生产关 KASAN） |
| `chrt -f -p <prio> <pid>` | 调整 IRQ 线程/RT 线程优先级 | IRQ 默认 50，RT 线程要错开规划 |

## 小节清单

| 小节 | 标题 | 笔记 |
|---|---|---|
| 2.1 | 历史与主线化：20 年长跑 | [2.1](2.1~2.3-历史与主线化-主线已有的实时改进-中断线程化.md#21-历史与主线化20-年长跑) |
| 2.2 | 主线已有的实时改进 | [2.2](2.1~2.3-历史与主线化-主线已有的实时改进-中断线程化.md#22-主线已有的实时改进) |
| 2.3 | 中断线程化：让中断也能被抢占 | [2.3](2.1~2.3-历史与主线化-主线已有的实时改进-中断线程化.md#23-中断线程化让中断也能被抢占) |
| 2.4 | 睡眠自旋锁与 rt_mutex | [2.4](2.4~2.6-睡眠自旋锁与rtmutex-抢占模型谱系-构建PREEMPTrt内核.md#24-睡眠自旋锁与-rt_mutex) |
| 2.5 | 抢占模型谱系 | [2.5](2.4~2.6-睡眠自旋锁与rtmutex-抢占模型谱系-构建PREEMPTrt内核.md#25-抢占模型谱系) |
| 2.6 | 构建 PREEMPT_RT 内核 | [2.6](2.4~2.6-睡眠自旋锁与rtmutex-抢占模型谱系-构建PREEMPTrt内核.md#26-构建-preempt_rt-内核) |

## 读完本章你应该能回答

- RT 三板斧各自消灭 1.2 延迟链里的哪一段？
- 为什么 RT 化要花 20 年？（提示：不是机制难，是给全内核的锁逐一定性）
- `ps -eLo comm | grep irq/` 看到 FIFO:50 意味着什么？怎么和你的 RT 线程错开？
- v6.12 之前和之后，「获得一个 RT 内核」的步骤差别是什么？

## 前置 / 后续

- **前置**：[ch01](../01-rt-fundamentals/README.md)（1.2 延迟链、1.3 PI 是本 chapter 的动机）
- **后续**：[ch03 硬件限制](../03-rt-hardware/README.md)（内核够不着的那部分延迟）
  → 实验 [`labs/01-build-rt-kernel`](../labs/README.md)（⬜）

## 本章技术债（诚实记录）

| 债 | 为什么现在不还 |
|---|---|
| 树莓派 5 构建实测（config、cmdline、验证输出） | 实验 01 未做，落地后回填真实数字 |
| printk kthreads/nbcon consoles 只提了名字 | 属主线化收尾细节，不影响使用；卡住时再深挖 |
