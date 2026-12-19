# 02-freertos —— 《Mastering the FreeRTOS Real Time Kernel》配套笔记

> **freestanding 路径 · 第 3 站**：在裸机空地上叠一个抢占式调度器——任务/队列/信号量/
> 中断管理，回答"没有 OS 怎么同时跑多件事"。内核下面依旧没有 OS，仍属 freestanding。
> 全路径主线见[仓库顶层 README](../README.md#这是一条-freestanding-学习路径)。
>
> 状态：✅ **12 章小节笔记全部写满**（2026-10-11；ch02–ch04 先行，ch01/ch05–ch12 第二批补齐）。
> 写作规范与 01-stm32 相同：一小节一篇（50–120 行）、篇号与书章号对齐、
> 每篇带"原书怎么说 / 实测是什么"坑点表与折叠 Q&A、头部互链对应实验。
> ⚠ 实验 ⬜ 未做（01-stm32/labs/01–06 未全通），现阶段笔记只讲机制，**实测数据待实验落地后补**。

## 配套教材

| 项 | 内容 |
|---|---|
| 首选 | **《Mastering the FreeRTOS Real Time Kernel: A Hands-On Tutorial Guide》**（Richard Barry，FreeRTOS 创始人） |
| 获取 | **官方免费 PDF**：[freertos.org 文档页](https://www.freertos.org/Documentation/RTOS_book.html)；官方仓库 [FreeRTOS/FreeRTOS-Kernel-Book](https://github.com/FreeRTOS/FreeRTOS-Kernel-Book)（Markdown 源） |
| 中译 | 社区译本：GitHub `brokensnow2/FreeRTOS-Kernel-Chinese-PDF`、`kashima19960/FreeRTOS-Kernel-Book-zh`。⚠ 非官方，API 行为以英文原版 + 源码为准 |
| 纸质备选 | 野火《FreeRTOS 内核实现与应用开发实战指南——基于STM32》（刘火良）——"第二视角"，讲内核实现 |
| 参考手册 | 《FreeRTOS Reference Manual》（API 逐条查阅，不精读） |

## 章节导航（官方章号）

| 章 | 主题 | 章导航 | 小节进度 | 对应实验 |
|---|---|---|---|---|
| ch01 | FreeRTOS 内核分发包 | [01-distribution](01-distribution/README.md) | ✅ **3 篇写满** | 贯穿（移植取材） |
| ch02 | 堆内存管理 | [02-heap-memory](02-heap-memory/README.md) | ✅ **3 篇写满** | 贯穿（01 的 heap_4 选型） |
| ch03 | 任务管理 | [03-task-management](03-task-management/README.md) | ✅ **6 篇写满** | [01-hello-task](labs/01-hello-task/README.md) |
| ch04 | 队列管理 | [04-queue-management](04-queue-management/README.md) | ✅ **5 篇写满** | [02-queue](labs/02-queue/README.md) |
| ch05 | 软件定时器管理 | [05-software-timers](05-software-timers/README.md) | ✅ **3 篇写满** | 后续追加 |
| ch06 | 中断管理 | [06-interrupt-management](06-interrupt-management/README.md) | ✅ **4 篇写满** | [03-semaphore](labs/03-semaphore/README.md)（二值信号量同步） |
| ch07 | 资源管理 | [07-resource-management](07-resource-management/README.md) | ✅ **4 篇写满** | [04-mutex-priority](labs/04-mutex-priority/README.md) |
| ch08 | 事件组 | [08-event-groups](08-event-groups/README.md) | ✅ **3 篇写满** | 后续追加 |
| ch09 | 任务通知 | [09-task-notifications](09-task-notifications/README.md) | ✅ **3 篇写满** | 后续追加 |
| ch10 | 低功耗支持 | [10-low-power](10-low-power/README.md) | ✅ **3 篇写满** | 后续追加 |
| ch11 | 开发者支持 | [11-developer-support](11-developer-support/README.md) | ✅ **4 篇写满** | 工具向，随用随查 |
| ch12 | 故障排查 | [12-troubleshooting](12-troubleshooting/README.md) | ✅ **3 篇写满** | 工具向，卡住时查 |

## C 语言索引：不想打开 `.c` 实验源码时看哪里

FreeRTOS 笔记里的 API 代码不只是“调用规则”，本批已把最容易误读的 C 语法补进对应小节：
函数指针、`void *`、`const`、输出参数、宏、结构体指针和 `&` 取地址。
实验源码仍保留在 `labs/`，但下面这些篇可以直接在笔记里读懂 C 写法。

| 想弄清的 C 写法 | 直接看哪篇 | 笔记里已经写的内容 |
|---|---|---|
| 任务函数 `void f(void *)`、函数指针 `TaskFunction_t`、函数名当参数、`const char * const`、`TaskHandle_t *` 输出参数、`NULL` | [3.1 任务函数与创建](03-task-management/3.1~3.3-任务函数的三条铁律-四态状态机-优先级与调度.md#31-任务函数的三条铁律与-xtaskcreate-五参数) | 「这一篇的 C 语言逐段拆」；解释 `xTaskCreate(vWorkerTask, ...)` 为什么不是调用函数 |
| `const void *`、`void *`、`&data`、`sizeof`、函数式宏 `pdMS_TO_TICKS`、`==` 与 `=` 的区别 | [4.2 阻塞语义与超时](04-queue-management/4.1~4.5-队列是什么-xQueueSendxQueueReceive的阻塞语义-FromISR家族-传大结构体-队列集QueueSet.md#42-xqueuesend--xqueuereceive-的阻塞语义与超时) | 「这一篇的 C 语言逐段拆」；解释队列 API 为什么总是传地址 |
| `typedef struct`、`sensor_frame_t *`、`&p`、`sizeof(指针)`、`static`、`%` 取余、`void *` 隐式转换 | [4.4 传指针的代价与规矩](04-queue-management/4.1~4.5-队列是什么-xQueueSendxQueueReceive的阻塞语义-FromISR家族-传大结构体-队列集QueueSet.md#44-传大结构体传指针的代价与规矩所有权问题) | 「这一篇的 C 语言逐段拆」；解释 `xQueueSend(q, &p, 0)` 为什么是 `&p` |
| 回调函数、函数指针 `TimerCallback_t`、字符串字面量、`(void *)0`、`pdFALSE/pdTRUE`、`%lu` | [5.1 单次与周期定时器](05-software-timers/5.1~5.3-单次vs周期定时器守护任务是什么-定时器命令队列-回调禁区.md#51-单次-vs-周期定时器守护任务是什么) | 「这一篇的 C 语言逐段拆」；解释 `vOnceCallback` 是登记地址而不是立刻执行 |
| `BaseType_t *` 输出参数、`&xWoken`、`volatile`、`->`、宏 `portYIELD_FROM_ISR`、`for (int i=...)` | [6.2 FromISR 规则与 yield](06-interrupt-management/6.1~6.4-二值信号量做中断同步-FromISR规则-中断优先级红线-计数信号量.md#62-fromisr-规则与-pxhigherprioritytaskwoken-机制) | 「这一篇的 C 语言逐段拆」；解释为什么 API 只置真、不置假，以及必须传地址 |
| `malloc/free`、`void *`、堆指针 | [2.1 为什么嵌入式里 malloc 是危险品](02-heap-memory/2.1~2.3-为什么嵌入式里malloc是危险品-heap_1~heap_5选型表-本仓选型heap_4.md#21-为什么嵌入式里-malloc-是危险品) | 标准库堆分配在嵌入式里的问题 |
| `FreeRTOSConfig.h` 里的 `#define configXXX` | [1.3 FreeRTOSConfig 逐项过一遍](01-distribution/1.1~1.3-分发包结构-portable层是什么-FreeRTOSConfig.h逐项.md#13-freertosconfigh-逐项过一遍本仓-01-实验的实际配置方向) | 配置宏如何变成编译期开关 |

> 这些篇的 C 代码都标注了「按 API 语义编写、未在本仓库环境实跑」；
> C 语法解释是确定的，API 行为仍以 FreeRTOS 官方源码/手册和后续真机实验为准。

## 板卡实物对照：本书的硬件落点

![NUCLEO-F103RB 板卡标注：①–⑪ 编号，右侧是完整图例](../hardware/figures/nucleo-f103rb-board-annotated.jpg)

> 本书讲 RTOS 软件（任务 / 队列 / 定时器 / 中断管理），不直接对应板上某个元件。
> 但所有代码最终跑在 **⑨ U5（STM32F103RBT6）** 上，任务栈、队列、堆都在片内 **20 KB SRAM** 里；
> 涉及 F103 硬件的篇（[10.3 睡眠档位与唤醒源](10-low-power/10.1~10.3-空闲钩子睡法-tickless的三步-F103的睡眠档位.md#103-f103-的睡眠档位sleepstopstandby与唤醒源配对)）
> 已就地内嵌这张图并注明编号。①–⑪ 完整定义见 [`hardware/README.md`](../hardware/README.md)。

## 先行讲解

书之外的机制铺垫（PendSV/SysTick/双栈、超级循环的局限）在
[01-stm32 补充 ch20 走向 FreeRTOS](../01-stm32/20-towards-freertos/README.md)——
**先读那三篇再进 ch03**，否则任务切换是黑盒。

- 实验：[labs/](labs/README.md)（01-hello-task → 04-mutex-priority）｜ 仓库顶层：[README](../README.md)
