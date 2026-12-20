# ch06 · 实时应用编程模式 —— 章节导航

> Bootlin 课程 Day 2 Morning · Lecture「Real-Time Applications programming patterns」。
> 用户态这一侧的全部纪律：POSIX RT API、线程配置、内存锁定、PI 互斥锁、IPC、周期任务。

## 本章讲什么

**实时应用就是普通 Linux 进程，但要遵守五条纪律：用对时钟（MONOTONIC）、
线程出生前配好属性、内存锁死且预 fault、热路径互斥锁开 PI、周期任务睡绝对截止。**
本章每节一条纪律，全部可直接照抄代码骨架。

## 只看这一页（速览）

**主线一句话**：RT 路径上不许出现任何「可能睡眠/分配/等不确定资源」的调用。

| 小节 | 一句话结论 |
|---|---|
| 6.1 POSIX RT API | 一套普通 POSIX 全搞定；时钟一律 `CLOCK_MONOTONIC` |
| 6.2 线程配置 | `pthread_attr_t` 出生前配齐：策略 + 亲和性 + 栈；`PTHREAD_EXPLICIT_SCHED` 最常漏 |
| 6.3 内存锁定 | `mlockall` + 预 fault 把 page fault 全部压到启动期；验收看 MajFlt/MinFlt 零增长 |
| 6.4 PI 互斥锁 | 用户态必须显式 `PTHREAD_PRIO_INHERIT`，否则 PI 链断在边界 |
| 6.5 IPC 纪律 | 热路径只用 mq/eventfd/共享内存+seqlock；`printf` 就是延迟事故 |
| 6.6 绝对截止 | 相对睡眠每期累积漂移（实测 +139ms/20 期），`TIMER_ABSTIME` 零漂移 |

**本章最容易踩的坑**

- `pthread_create` 之后再 `chrt`——中间窗口线程以普通策略跑过（6.2）
- 用了 REALTIME 时钟——NTP 校时那天全班翻车，一律 MONOTONIC（6.1/6.6）
- `mlockall` 一调就完——不摸页物理页没分配，预 fault 是另一半（6.3）
- RT 线程里 `printf` 调试——内部拿锁 + 可能阻塞 flush（6.5）
- `for(;;){ work(); sleep(T); }`——相对睡眠必漂，周期任务用绝对截止（6.6）

## API 速查卡

| API | 一句话作用 | 易错点 |
|---|---|---|
| `pthread_attr_setinheritsched(EXPLICIT)` | 让 attr 里的策略生效 | 漏了它 schedparam 被忽略 |
| `pthread_attr_setaffinity_np()` | 出生即绑核 | 配合 isolcpus（5.4） |
| `mlockall(MCL_CURRENT\|MCL_FUTURE)` | 锁内存 | ulimit -l / CAP_IPC_LOCK |
| `pthread_mutexattr_setprotocol(PRIO_INHERIT)` | 用户态 PI | 跨进程再加 PROCESS_SHARED |
| `clock_nanosleep(MONOTONIC, TIMER_ABSTIME, &next)` | 睡到绝对网格点 | macOS 无此调用，需 Linux |
| `clock_gettime(CLOCK_MONOTONIC)` | 读单调时钟 | 别用 gettimeofday（REALTIME） |
| `mq_send` / `eventfd` / `signalfd` | 有界 IPC / 通知 | 信号处理器里只能用 async-signal-safe |

## 小节清单

| 小节 | 标题 | 笔记 |
|---|---|---|
| 6.1 | POSIX 实时 API 总览 | [6.1](6.1~6.3-POSIX实时API-线程配置-内存锁定与栈预fault.md#61-posix-实时-api-总览) |
| 6.2 | 线程创建与配置 | [6.2](6.1~6.3-POSIX实时API-线程配置-内存锁定与栈预fault.md#62-线程创建与配置) |
| 6.3 | 内存锁定与栈预 fault | [6.3](6.1~6.3-POSIX实时API-线程配置-内存锁定与栈预fault.md#63-内存锁定与栈预-fault) |
| 6.4 | 互斥锁与优先级继承 | [6.4](6.4~6.6-互斥锁与PI-IPC与信号纪律-周期任务绝对截止.md#64-互斥锁与优先级继承) |
| 6.5 | IPC 与信号纪律 | [6.5](6.4~6.6-互斥锁与PI-IPC与信号纪律-周期任务绝对截止.md#65-ipc-与信号纪律) |
| 6.6 | 周期任务：绝对截止防漂移 | [6.6](6.4~6.6-互斥锁与PI-IPC与信号纪律-周期任务绝对截止.md#66-周期任务绝对截止防漂移) |

## 读完本章你应该能回答

- 为什么 RT 线程要在 attr 里配策略而不是创建后 chrt？
- `mlockall` 之后为什么还要「摸内存」？怎么验收？
- PI 互斥锁为什么不是默认的？漏开会发生什么（回 1.3）？
- 相对睡眠为什么必漂？绝对截止的正确骨架是什么？

## 前置 / 后续

- **前置**：[ch05](../05-rt-tuning/README.md)（5.4 隔离核、5.5 内存是本章的系统侧前提）
- **后续**：[ch07 调试实战](../07-rt-debugging/README.md)（把本章纪律当验收清单跑一遍）

## 本章技术债（诚实记录）

| 债 | 为什么现在不还 |
|---|---|
| 6.6 漂移实测在 macOS 主机侧完成（手工等价 ABSTIME） | macOS 无 `clock_nanosleep`；Linux 形态已给出，真机实验时复跑 |
| 无锁 ring/seqlock 只给了选型建议 | 正确实现内存序门槛高；用到时引成熟库（boost::lockfree）再展开 |
