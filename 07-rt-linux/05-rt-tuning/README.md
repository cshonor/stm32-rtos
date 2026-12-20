# ch05 · 内核设施与系统调优 —— 章节导航

> Bootlin 课程 Day 2 Morning · Lecture「Kernel infrastructures and configuration」。
> 从「有 RT 内核」到「有一个安静的核给你跑实时任务」。

## 本章讲什么

**系统侧调优四件套：调度策略（FIFO/RR/DEADLINE）、亲和性（线程绑核 + IRQ 绑核）、
CPU 隔离三件套（isolcpus/nohz_full/rcu_nocbs）、内存确定性（mlockall/禁 swap/大页）。**
收尾 5.6 把 ch02–ch05 串成一张可照抄的 HFT 调优清单。

## 只看这一页（速览）

**主线一句话**：造一个「无人打扰的核」，把 RT 线程放上去，并把内存全部锁死。

| 小节 | 一句话结论 |
|---|---|
| 5.1 驱动实时纪律 | 短临界区、IRQ 只敲门、活推线程——别自造最长不可抢占区 |
| 5.2 调度策略 | FIFO 抢到底 / RR 同级轮转 / DEADLINE 按预算准入（带宽隔离） |
| 5.3 CPU 与 IRQ 亲和性 | `taskset`/`chrt` 管线程、`smp_affinity` 管 IRQ；先停 irqbalance |
| 5.4 CPU 隔离三件套 | isolcpus 挡线程、nohz_full 停 tick、rcu_nocbs 挪回调——缺一不可 |
| 5.5 内存确定性 | `mlockall` + 禁 swap + 预 fault + 大页；page fault 是延迟大户 |
| 5.6 HFT 调优清单 | 编译选项 → boot 参数 → 运行时脚本 → cyclictest 验收 |

**本章最容易踩的坑**

- 忘停 irqbalance——IRQ 绑定被「优化」回隔离核（5.3，翻车点 TOP1）
- `smp_affinity` 当 CPU 号写——写的是掩码：CPU 2 = 0x4（5.3）
- 只配 `isolcpus` 就收工——挡得住线程挡不住 tick 和 RCU，三件套才闭环（5.4）
- FIFO:99 拉满——饿死所有内核线程（含 IRQ 线程默认 50），先规划优先级空间（5.2）
- `swapoff` 当完整答案——lazy fault、回收扫描还在，`mlockall` + 预 fault 才完整（5.5）

## API / 命令速查卡

| API / 命令 | 一句话作用 | 易错点 |
|---|---|---|
| `sched_setscheduler(FIFO/RR)` | 进实时调度类 | 优先级空间先规划（IRQ 线程占 50） |
| `sched_attr` + `SCHED_DEADLINE` | 声明 (runtime, deadline, period) 准入控制 | 超配返回 EINVAL |
| `taskset -c 2 chrt -f 80 ./app` | 绑核 + 定策略优先级 | 改已运行线程用 `taskset -pc` |
| `echo 3 > /proc/irq/N/smp_affinity` | IRQ 绑 CPU 0-1 | 掩码！先停 irqbalance |
| `isolcpus=2-3 nohz_full=2-3 rcu_nocbs=2-3` | boot 隔离三件套 | 验证看 `/sys/devices/system/cpu/{isolated,nohz_full,rcu_nocbs}` |
| `mlockall(MCL_CURRENT\|MCL_FUTURE)` | 锁全部内存 | 还要预 fault；ulimit -l 先调大（6.3） |
| `echo performance > .../scaling_governor` | 锁频 | C-state 要单独禁（3.2） |

## 小节清单

| 小节 | 标题 | 笔记 |
|---|---|---|
| 5.1 | 驱动开发的实时纪律 | [5.1](5.1~5.3-驱动实时纪律-调度策略FIFORRDEADLINE-CPU与IRQ亲和性.md#51-驱动开发的实时纪律) |
| 5.2 | 调度策略：FIFO / RR / DEADLINE | [5.2](5.1~5.3-驱动实时纪律-调度策略FIFORRDEADLINE-CPU与IRQ亲和性.md#52-调度策略fifo--rr--deadline) |
| 5.3 | CPU 与 IRQ 亲和性 | [5.3](5.1~5.3-驱动实时纪律-调度策略FIFORRDEADLINE-CPU与IRQ亲和性.md#53-cpu-与-irq-亲和性) |
| 5.4 | CPU 隔离三件套 | [5.4](5.4~5.6-CPU隔离三件套-内存确定性-HFT调优清单.md#54-cpu-隔离三件套) |
| 5.5 | 内存管理与确定性 | [5.5](5.4~5.6-CPU隔离三件套-内存确定性-HFT调优清单.md#55-内存管理与确定性) |
| 5.6 | HFT 调优清单 | [5.6](5.4~5.6-CPU隔离三件套-内存确定性-HFT调优清单.md#56-hft-调优清单) |

## 读完本章你应该能回答

- 绑核（5.3）和隔离（5.4）的分工是什么？为什么两个都要？
- 三件套各自挡什么？验证命令是什么？
- SCHED_DEADLINE 的「带宽隔离」解决了 FIFO 的什么根本问题？
- 验收隔离效果的最终手段是什么？（提示：回 ch04）

## 前置 / 后续

- **前置**：[ch02](../02-preempt-rt/README.md)（IRQ 线程优先级 50 是规划前提）、[ch04](../04-rt-benchmark/README.md)（验收工具）
- **后续**：[ch06 应用编程模式](../06-rt-app-patterns/README.md)（5.5 的用户态落地：mlockall/预 fault）
  → 实验 [`labs/02-cyclictest-bench`](../labs/README.md)（⬜）

## 本章技术债（诚实记录）

| 债 | 为什么现在不还 |
|---|---|
| 树莓派 5 上三件套 + cyclictest 前后对比实测 | 实验 02 未做，落地后回填 Max 对比表 |
| SCHED_DEADLINE 只讲概念没给完整 demo | 树莓派/Linux 真机实验时补 sched_attr 完整示例 |
| NUMA 只提了一句 | Pi 5 单节点用不上；x86 服务器场景用到再展开 |
