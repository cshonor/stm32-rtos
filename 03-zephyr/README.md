# 03-zephyr —— 《Zephyr RTOS Embedded C Programming》配套笔记

> **freestanding 路径 · 第 4 站（终点）**：工程化 RTOS——devicetree + Kconfig + west，
> 把前几站的手工配置变成描述文件，回答"量产项目怎么组织一个 freestanding 工程"。
> 启动链由 Zephyr 接管，但执行环境仍非 hosted。全路径主线见[仓库顶层 README](../README.md#这是一条-freestanding-学习路径)。
>
> 状态：✅ **12 章小节笔记全部写满**（2026-10-11；ch04/ch05 先行，ch01–ch03/ch06–ch12 第二批补齐）。
> 写作规范与 01-stm32 相同：一小节一篇、篇号与书章号对齐、
> 每篇带"原书怎么说 / 实测是什么"坑点表与折叠 Q&A、头部互链对应实验。
> ⚠ 启动条件未达成（01-stm32/labs/01–06 + 02-freertos/labs/01–04 未全通），现阶段笔记只讲机制，
> **且内容以 [Zephyr 官方文档](https://docs.zephyrproject.org) 为准**——
> 书固定在 2024 年 API，冲突处记进"原书怎么说 / 实际是什么"表。

## 配套教材

| 项 | 内容 |
|---|---|
| 首选 | **《Zephyr RTOS Embedded C Programming: Using Embedded RTOS POSIX API》**（Andrew Eliasz, Apress 2024，677 页，ISBN 9798868801068） |
| 定位 | Zephyr 唯一成体系的专门书：构建系统（west+Kconfig+devicetree）/ 多线程 / IPC / 文件系统 / BLE / 网络 / ZBus / Renode |
| 辅助 | **官方文档**（随版本更新；书的 API 有年代差，以它为准绳） |
| 避坑 | 2025 自费出版《Zephyr RTOS for Embedded Developers》（Norms Albert）不作主线 |

## 章节导航（书章号）

| 章 | 主题 | 章导航 | 小节进度 | 对应实验 |
|---|---|---|---|---|
| ch01 | 导论 | [01-introduction](01-introduction/README.md) | ✅ **3 篇写满** | 贯穿 |
| ch02 | RTOS 基础复习 | [02-rtos-fundamentals](02-rtos-fundamentals/README.md) | ✅ **3 篇写满** | 与 02-freertos/labs/01–04 对照 |
| ch03 | 开发环境与构建原理 | [03-dev-environment-build](03-dev-environment-build/README.md) | ✅ **4 篇写满** | [01-hello](labs/01-hello/README.md)（west 构建） |
| ch04 | 多线程 | [04-multithreading](04-multithreading/README.md) | ✅ **6 篇写满** | [01-hello](labs/01-hello/README.md) |
| ch05 | 队列/管道/邮箱/workqueue | [05-ipc-workqueues](05-ipc-workqueues/README.md) | ✅ **4 篇写满** | [02-threads-msgq](labs/02-threads-msgq/README.md) |
| ch06 | 文件系统 | [06-filesystems](06-filesystems/README.md) | ✅ **3 篇写满** | 后续追加 |
| ch07 | BLE | [07-ble](07-ble/README.md) | ✅ **3 篇写满** | F103 无 BLE，选读 |
| ch08 | Ethernet/WiFi/TCP-IP | [08-networking](08-networking/README.md) | ✅ **3 篇写满** | 后续追加 |
| ch09 | DeviceTree（SPI/I2C） | [09-devicetree](09-devicetree/README.md) | ✅ **5 篇写满** | 贯穿（每个实验的 overlay） |
| ch10 | Renode 仿真 | [10-renode](10-renode/README.md) | ✅ **3 篇写满** | 无板替代路径 |
| ch11 | ZBus | [11-zbus](11-zbus/README.md) | ✅ **3 篇写满** | 后续追加 |
| ch12 | Wi-Fi 专题 | [12-wifi](12-wifi/README.md) | ✅ **3 篇写满** | F103 无 Wi-Fi，选读 |

## C 语言索引：不想打开 `.c` 实验源码时看哪里

Zephyr 的难点不只在 API，更在**大量编译期生成的 C**：`CONFIG_*` 宏、devicetree 宏族、
`K_*` 超时宏、静态注册宏展开出来的结构体初始化器。本批已把最容易误读的 C 语法补进对应小节——
看笔记就能读懂，不必先打开 `src/main.c` 或 build 目录里自动生成的头文件。
实验源码仍留在 `labs/`，一行未改。

| 想弄清的 C 写法 | 直接看哪篇 | 笔记里已经写的内容 |
|---|---|---|
| `#include <...>`、`int main(void)` 里的 `(void)`、`printk`、`%d\n`、`CONFIG_*` 宏从 `prj.conf` → `autoconf.h` → C 宏、`return 0`、`prj.conf` 不是 C | [3.2 应用最小骨架](03-dev-environment-build/3.1~3.4-west-一个Zephyr应用的最小骨架-Kconfig怎么工作-构建产物解剖.md#32-一个-zephyr-应用的最小骨架cmakeliststxt--prjconf--appoverlay) | 「这一篇的 C 语言逐段拆」；解释为什么 `CONFIG_MAIN_STACK_SIZE` 能直接当整数用 |
| `K_THREAD_STACK_DEFINE`、`static struct k_thread`、`k_tid_t`、`&`、`函数名退化成函数地址`、`void *a,b,c` 三参数、`K_THREAD_STACK_SIZEOF`、`K_NO_WAIT` / `K_MSEC`、`K_THREAD_DEFINE` | [4.2 创建线程两法](04-multithreading/4.1~4.3-线程是什么-创建线程两法-优先级两个世界.md#42-创建线程两法k_thread_create-vs-k_thread_define) | 「这一篇的 C 语言逐段拆」；解释 `k_thread_create(..., vLedEntry, ...)` 传的是函数地址，不是调用结果 |
| `K_MSGQ_DEFINE`、`sizeof(uint32_t)`、`&sensor_q` 与 `&v` 的区别、`==` 与 `=`、Zephyr 的 `0` / 负 errno 返回值、`K_MSEC` 不是 int、`%u` | [5.1 k_msgq 与 FreeRTOS 队列对照](05-ipc-workqueues/5.1~5.4-k_msgq-k_pipe-k_mbox邮箱-workqueue.md#51-k_msgq与-freertos-queue-的逐项对照) | 「这一篇的 C 语言逐段拆」；解释 `k_msgq_put(&q, &v, ...)` 为什么必须取地址、写成 `v` 为什么错 |
| `#define`、`DT_NODELABEL` / `DT_ALIAS` / `DT_PROP` / `DT_REG_ADDR` 宏族、`#if / #else / #endif` 条件编译、`static const struct ...` 指定初始化器、`&led`、`const struct device *`、`DEVICE_DT_GET`、`!device_is_ready` | [9.2 DT 宏族与设备模型](09-devicetree/9.1~9.5-dts语法复习与Zephyr特有部分-从dts到C-app.overlay实战-SPII2C驱动实例解剖-与Linux设备树的对照表.md#92-从-dts-到-cdt_-宏族device_dt_getstruct-device) | 「这一篇的 C 语言逐段拆」；解释 devicetree 宏不是运行时函数，而是编译期展开成立即数或初始化器 |

> 这些篇的 C 代码按 Zephyr API 语义编写、**笔记内的 C 片段仍未逐个编译实跑**。
> 本机 2026-12-15 已装 west 1.5.0 + Zephyr SDK 1.0.1，实测过的是
> [samples/hello_world](samples/hello_world/) 在 `qemu_cortex_m3` 上的编译与 QEMU 运行
> （见 [labs/01-hello](labs/01-hello/README.md)），不等于各篇示例片段验证通过。
> C 语法解释是确定的，宏展开结果与 API 行为以 [Zephyr 官方文档](https://docs.zephyrproject.org)
> 和构建生成的 `autoconf.h` / `devicetree_generated.h` 为准。
> 想补 C 本体（指针、结构体、函数指针、位运算）回查 [01-stm32 的 C 语言索引](../01-stm32/README.md)，
> 想对照 API 参数语义看 [02-freertos 的 C 语言索引](../02-freertos/README.md)。

## 板卡实物对照：设备树描述的是哪块板

![NUCLEO-F103RB 板卡标注：①–⑪ 编号，右侧是完整图例](../hardware/figures/nucleo-f103rb-board-annotated.jpg)

> Zephyr 用设备树描述硬件：`led0` 别名最终指向 **⑧ 那颗绿色用户灯（PA5）**，
> **⑨ U5** 是跑内核的芯片，**① CN1 / ③ U2** 是烧录调试通路。
> 涉及 F103 硬件与手写寄存器对照的篇（[1.3 板卡与架构](01-introduction/1.1~1.3-Zephyr家谱-内核vs平台-支持的板卡与架构.md#13-支持的板卡与架构为什么换板不改应用是设计目标)、
> [9.3 overlay 实战](09-devicetree/9.1~9.5-dts语法复习与Zephyr特有部分-从dts到C-app.overlay实战-SPII2C驱动实例解剖-与Linux设备树的对照表.md#93-appoverlay-实战给-nucleo_f103rb-加一个-led按钮节点)、[9.5 与手写寄存器对照](09-devicetree/9.1~9.5-dts语法复习与Zephyr特有部分-从dts到C-app.overlay实战-SPII2C驱动实例解剖-与Linux设备树的对照表.md#95-与-linux-设备树的对照表以及与-01-stm32-手写寄存器的收尾)）
> 已就地内嵌这张图并注明编号。①–⑪ 完整定义见 [`hardware/README.md`](../hardware/README.md)。

## 与 freertos 轨的对照关系

Zephyr 是**第二遍**：02-freertos/labs/01–04 的四个实验在 03-zephyr/labs/ 有一一对应的重做
（任务→线程、队列→msgq、信号量→k_sem、互斥量+优先级→k_mutex）。
笔记里也保留"与 FreeRTOS 对照"小节——**学两遍 = 记两遍**。

- 实验：[labs/](labs/README.md)（01-hello → 04-mutex-priority）｜ 仓库顶层：[README](../README.md)

## 旁支选读

不进书章序列的横向对照篇，按需读，不影响主线进度：

- [RT-Thread 对照：第三种 RTOS 路线，以及为什么不单开一条轨](rt-thread-contrast.md)
  —— FreeRTOS / RT-Thread / Zephyr 三方在内核层与中间件层的逐项对照；结论是 RT-Thread 与
  Zephyr 同层、机制重叠约 80%，故作旁支而非第 5 站。含优先级方向、邮箱 4 字节、
  三套堆 + mempool、FinSH 可观测性等坑点。
