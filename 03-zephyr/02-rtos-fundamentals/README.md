# ch02 · RTOS 基础复习 —— 章节导航

> 书第 2 章 · 对应实验：与 [`02-freertos/01–04`](../../02-freertos/labs/README.md) 概念对照
> 章导航：本篇

## 本章讲什么

**把 RTOS 通用概念（任务、调度、抢占、优先级反转、IPC）用 Zephyr 的词汇
重新讲一遍。**对本仓库的读者这章是"复习 + 换词表"：
机制在 [01-stm32 ch20](../../01-stm32/20-towards-freertos/README.md)
和 [02-freertos ch03](../../02-freertos/03-task-management/README.md)
已经学过，这里重点是**同一件事在 Zephyr 里叫什么名字**。

## 只看这一页（速览）

**主线一句话**：本章解决"学过 FreeRTOS 的人怎么换到 Zephyr 词汇"——一张总对照表打底，再逐个校准两处最大的世界观差异：优先级坐标系（方向相反 + 负数协作世界）和"实时"承诺的真实边界。

| 小节 | 一句话结论 |
|---|---|
| 2.1 | 语义最近的一对是 queue↔k_msgq；k_mutex 可重入带所有权 ≠ 二值信号量；Zephyr 里叫 "queue" 的是指针链表 |
| 2.2 | Zephyr 数字越小越优先，负数 = 协作式（不被任何线程抢占）；新手线程一律用非负优先级 |
| 2.3 | 实时 = 最坏情况有界且可分析，不是"快"；优先级反转两内核同解——带继承的 mutex |

本章最容易踩的坑：

- 按 FreeRTOS 肌肉记忆给"最重要的线程"配大数字，结果它最后才跑（2.2）
- 在协作式线程里写长活/死循环 = 整个抢占式世界停摆（2.2 Q2）
- 拿 k_sem 当互斥锁用：它没有所有权和优先级继承，优先级反转无药（2.1 坑 2 / 2.3）
- 用相对延时叠加做周期任务必然漂移，严格周期用 k_timer 或绝对时刻（2.1 坑 1 / 2.3）
- 以为 tickless 是精度特性——它是省电特性（2.3）

## API 速查卡

| API / 命令 / 配置项 | 一句话作用 | 易错点 |
|---|---|---|
| `k_sleep` / `k_msleep`（2.1） | 相对延时睡眠 | 至少睡满 n（向上对齐 tick）；严格周期别用它 |
| `k_yield`（2.1） | 主动让出 CPU | 只让给同级，没有同级等于白让 |
| `k_msgq`（2.1） | 消息队列：值拷贝 + 环形缓冲 | FreeRTOS queue 的对应物是它，不是 k_queue |
| `k_queue`（2.1） | 指针链表队列 | 只搬指针，内存所有权归应用自己管 |
| `k_sem`（2.1） | 计数信号量 | 无所有权、无继承，别当互斥锁用 |
| `k_mutex`（2.1/2.3） | 互斥锁：可重入 + 所有权 + 优先级继承 | 解锁次数要与加锁配对；优先级反转的唯一解药 |
| `k_timer`（2.1/2.3） | 软定时器 | 周期不漂移的正规手段（对应 vTaskDelayUntil 的用途） |
| `K_NO_WAIT` / `K_FOREVER` / `K_MSEC(n)`（2.1） | 统一超时类型 `k_timeout_t` | 全内核一套，所有带超时的 API 都吃它 |
| `CONFIG_NUM_COOP_PRIORITIES` / `CONFIG_NUM_PREEMPT_PRIORITIES`（2.2） | 协作式 / 抢占式优先级范围 | 负数协作、非负抢占；数字小 = 优先 |
| `CONFIG_NUM_METAIRQ_PRIORITIES`（2.2） | Meta-IRQ 优先级层数 | 占用协作式区间最低端，可抢占普通协作式 |
| `CONFIG_TICKLESS_KERNEL`（2.3） | 无周期 tick，睡到下个事件才醒 | 省电特性，不是精度特性 |
| `CONFIG_SYS_CLOCK_TICKS_PER_SEC`（2.3） | tick 频率 | k_sleep 等超时以 tick 为粒度向上对齐 |

## 小节清单

| 小节 | 标题 | 笔记 |
|---|---|---|
| 2.1 | 词汇对照表：task→thread、queue→msgq、semaphore→k_sem…… | [2.1-词汇对照表](2.1~2.3-词汇对照表-优先级体系的世界观差异-确定性deadlines.md#21-词汇对照表taskthreadqueuemsgqsemaphorek_sem) ✅ |
| 2.2 | 优先级体系的世界观差异：FreeRTOS 正数向上 vs Zephyr 负数协作 | [2.2-优先级两个世界](2.1~2.3-词汇对照表-优先级体系的世界观差异-确定性deadlines.md#22-优先级体系的世界观差异freertos-正数向上-vs-zephyr-负数协作) ✅ |
| 2.3 | 确定性、 deadlines 与"实时"到底承诺什么 | [2.3-确定性与实时](2.1~2.3-词汇对照表-优先级体系的世界观差异-确定性deadlines.md#23-确定性deadlines-与实时到底承诺什么) ✅ |

## 读完本章你应该能回答

- FreeRTOS 的任务优先级和 Zephyr 的线程优先级，数字方向各是什么样？
- "协作式线程"在 Zephyr 里是一等公民，FreeRTOS 里为什么没有对应物？
- 同一个优先级反转剧本，在两个内核里的解药分别叫什么？

## 前置 / 后续

- **前置**：[02-freertos ch03 任务管理](../../02-freertos/03-task-management/README.md)
- **后续**：[ch03 开发环境与构建原理](../03-dev-environment-build/README.md)

## 本章技术债（诚实记录）

| 债 | 为什么现在不还 |
|---|---|
| 无实测输出 | 概念对照章，不依赖实验；延时/tick 行为差异待 01-hello 落地后补验证 |
| 对照表只覆盖主线 IPC | mailbox、spinlock、SMP 相关对象未列；F103 单核用不上，需要时补 |
