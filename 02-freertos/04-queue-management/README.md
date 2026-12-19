# ch04 · 队列管理 —— 章节导航

> 书第 4 章 · 对应实验：[`02-freertos/labs/02-queue`](../labs/02-queue/README.md)（⬜ 未做）
> 章导航：本篇

## 本章讲什么

**队列是 FreeRTOS 里任务与任务、ISR 与任务之间传数据的唯一正规通道。**
本章回答：队列内部长什么样（环形缓冲 + 两个阻塞名单）、收发时的阻塞语义、
以及为什么传大结构体要传指针而不是传值。

裸机篇 [ch10.5 环形缓冲](../../01-stm32/10-interrupts/README.md) 手写过一个
ISR→主循环的 ring buffer；FreeRTOS 队列就是那个思路的**带阻塞语义的正式版**。

## 只看这一页（速览）

**主线一句话**：队列是任务间、ISR 与任务间传数据的唯一正规通道——4.1 立结构
（环形缓冲 + 值拷贝 + 两个等待名单），4.2 讲 `xTicksToWait` 的阻塞三态与唤醒
顺序，4.3 给 ISR 专用的 FromISR 家族，4.4 谈传指针的所有权三铁律，4.5 用队列
集实现"阻塞在多个来源的并集上"。

| 小节 | 一句话结论 |
|---|---|
| 4.1 队列是什么 | 队列 = 环形缓冲 + 两个等待名单；值拷贝进出都是 memcpy、天然免同步；长度和单项大小创建时锁死 |
| 4.2 阻塞语义与超时 | `xTicksToWait` 三态：0 不阻塞 / N 超时 / portMAX_DELAY 死等；唤醒优先级优先、同级 FIFO |
| 4.3 FromISR 家族 | ISR 里只能用 FromISR 变体，满了立刻失败丢数据；woken + `portYIELD_FROM_ISR` 让高优先级任务退出中断即接手 |
| 4.4 传指针的代价与规矩 | 单项 > 16~32B 考虑传指针；三铁律：长寿命存储、发送后不碰、释放责任写死；只要最新值用长度 1 + Overwrite |
| 4.5 队列集 | 一个任务阻塞在多个队列/信号量的并集上；select 返回句柄后还要再 receive/take 一次 |

**本章最容易踩的坑**

- 把指向局部变量的指针塞进队列：函数返回后指针变野指针（4.4）
- ISR 里调普通版队列 API = 未定义行为，必须 FromISR（4.3）
- ISR 丢字节的对策是让消费端更快，不是加大队列——缓冲不是解药（4.3）
- 队列集容量必须 ≥ 成员长度之和，且注册时成员必须为空，否则 `pdFAIL`（4.5）
- select 拿到句柄不等于数据已取出，还要对句柄再 receive/take 一次（4.5）

## API 速查卡

| API / 命令 | 一句话作用 | 易错点 |
|---|---|---|
| `xQueueCreate(len, size)` | 建队列：长度 + 单项大小 | 两参数创建时锁死，写反了容量直接不对 |
| `xQueueSend(q, &x, wait)` | 尾部发送（值拷贝进队列） | 是 `xQueueSendToBack` 宏别名；插队要用 `xQueueSendToFront` |
| `xQueueReceive(q, &buf, wait)` | 头部取出（拷出后该格作废） | 返回值只有 `pdPASS`/`pdFAIL`，失败原因要靠自己分支处理 |
| `uxQueueMessagesWaiting(q)` | 查当前队列里几条数据 | 只供调试，别拿来轮询代替阻塞 |
| `pdMS_TO_TICKS(ms)` | ms 转 tick 的超时写法 | 有 ±1 tick 量化误差 |
| `portMAX_DELAY` | 死等到操作成功 | 依赖 `INCLUDE_vTaskSuspend=1`，否则退化成约 49 天 |
| `xQueueSendFromISR(q, &x, &woken)` | ISR 里发队列 | 无超时参数，满立刻 `errQUEUE_FULL` 丢数据 |
| `portYIELD_FROM_ISR(woken)` | ISR 尾部请求切到被唤醒的高优先级任务 | woken 必须自己初始化 `pdFALSE`；不调最多白等一个 tick |
| `configMAX_SYSCALL_INTERRUPT_PRIORITY` | 中断优先级红线 | 数值 ≥ 它才能调 FromISR；方向与任务优先级相反 |
| `xQueueOverwrite(q, &x)` | 长度 1 队列覆盖写，永远成功 | 静默丢旧值，逐条必达的数据别用它 |
| `xQueuePeek(q, &buf, wait)` | 读一份但不从队列移除 | 和 Receive 混用会打乱"谁取走数据"的语义 |
| `xQueueCreateSet(n)` / `xQueueAddToSet` / `xQueueSelectFromSet` | 队列集：阻塞在多个来源的并集上 | 容量 ≥ 成员长度之和；注册时成员必须为空；select 后还要再 receive 一次 |

## 小节清单

| 小节 | 标题 | 状态 |
|---|---|---|
| [4.1 队列是什么](4.1~4.5-队列是什么-xQueueSendxQueueReceive的阻塞语义-FromISR家族-传大结构体-队列集QueueSet.md#41-队列是什么fifo-环形缓冲--值拷贝语义) | FIFO 环形缓冲 + 值拷贝语义 | ✅ |
| [4.2 阻塞语义与超时](4.1~4.5-队列是什么-xQueueSendxQueueReceive的阻塞语义-FromISR家族-传大结构体-队列集QueueSet.md#42-xqueuesend--xqueuereceive-的阻塞语义与超时) | xTicksToWait 三态、唤醒顺序 | ✅ |
| [4.3 FromISR 家族](4.1~4.5-队列是什么-xQueueSendxQueueReceive的阻塞语义-FromISR家族-传大结构体-队列集QueueSet.md#43-fromisr-家族为什么-isr-里必须用另一套-api) | ISR 专用 API 与 pxHigherPriorityTaskWoken | ✅ |
| [4.4 传指针的代价与规矩](4.1~4.5-队列是什么-xQueueSendxQueueReceive的阻塞语义-FromISR家族-传大结构体-队列集QueueSet.md#44-传大结构体传指针的代价与规矩所有权问题) | 大结构体、所有权、xQueueOverwrite | ✅ |
| [4.5 队列集](4.1~4.5-队列是什么-xQueueSendxQueueReceive的阻塞语义-FromISR家族-传大结构体-队列集QueueSet.md#45-队列集-queue-set一个任务等多个队列) | xQueueSelectFromSet 并集阻塞（实验 03 对位） | ✅ |

## 读完本章你应该能回答

- 队列满时发送方有哪三种选择？（参数 xTicksToWait 的三种取值）
- 队列为什么既存数据又存两个"等待名单"？（读空名单 / 写满名单）
- `xQueueSendFromISR` 为什么不能阻塞？`pxHigherPriorityTaskWoken` 是干什么的？
- 覆盖式队列（长度 1 + xQueueOverwrite）和普通队列分别适合什么数据？
- 给队列发一个指向局部变量的指针，错在哪？

## 前置 / 后续

- **前置**：[ch03 任务管理](../03-task-management/README.md)（Blocked 态就是队列语义的燃料）
  + [ch20.2 队列与信号量](../../01-stm32/20-towards-freertos/20.1~20.3-任务与调度的硬件落点-队列与信号量-什么时候该上RTOS.md#202-队列与信号量isr--任务之间怎么传数据)
- **后续**：[ch06 中断管理](../06-interrupt-management/README.md)（ISR 下半部的正规做法）
  → 实验 [`02-freertos/labs/02-queue`](../labs/02-queue/README.md)

## 本章技术债（诚实记录）

| 债 | 为什么现在不还 |
|---|---|
| 小节无实测数据 | 实验 02/03 未做；届时对照"手写 ring buffer vs xQueue"补实测对比 |
