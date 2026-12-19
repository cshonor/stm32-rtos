# Cross-ref · 数字逻辑 ↔ STM32 / 嵌入式 Linux

> **Core Concept:** 同一个数字硬件事实，在裸机 C 中表现为寄存器操作，在 Linux 中表现为驱动模型。
> **Link Target:** [STM32 3.1](../../01-stm32/03-embedded-system-programming/3.1~3.3-embedded-system-programming.md#31-使用-nucleo-f030r8-开发板) · [I/O 系统](../ch09_io_online/9.0_I-O系统与RPi实践.md)

| 数字/ARM 模块 | 硬件事实 | STM32 / Linux 落点 |
|---|---|---|
| GPIO | 组合输出 + 输入采样 | `ODR/BSRR/IDR`；Linux GPIO 子系统 |
| 定时器 | 计数器 + 比较器 + 时钟 | 输入捕获、PWM、周期中断 |
| EXTI / NVIC / GIC | 事件同步 + 优先级仲裁 | 中断向量、共享中断、上下半部 |
| Flash / SRAM | 存储器阵列 | `.text/.data/.bss`、DMA 缓冲区 |
| MMIO | 外设寄存器位于地址空间 | `volatile` 指针；Linux `ioremap/readl/writel` |
| Cache | 存储层次 | DMA 一致性、缓存维护、性能 |

## 板卡实物对照：本节内容在板子哪儿

![NUCLEO-F103RB 板卡标注：①–⑪ 编号，右侧是完整图例](../../hardware/figures/nucleo-f103rb-board-annotated.jpg)

> 同一张板卡实物图按「本节涉及板上哪个位置」放进多篇笔记：上半是 ST-LINK/V2-1 调试器，
> 下半是目标板；红色编号对应右侧图例，橙色虚线框圈住用户 LED。**图就直接在这篇笔记里，已经显示在上面，不用点开**；
> 看不清就把页面放大。上面那行 `![...](...)` 只是告诉阅读器去哪儿找这张图，不是要跳转的链接。

**本节对应：⑧ / ⑨ / ④ / ⑤** —— 这张硬件对照表里的 GPIO、定时器、中断、Flash/SRAM，实物全部在这张图上：⑧ 灯、⑨ 芯片、④ 晶振、⑤ 按键。

## 三条最直接的对应

### 1. `volatile` 来自 MMIO 语义

```c
GPIOA->ODR |= (1u << 5);
```

这不是普通 RAM 变量：

- 每次访问都可能触发总线事务；
- 硬件可能异步改变其他位；
- 编译器不能删除或合并访问。

### 2. BSRR 来自“单 bit 原子更新”

`ODR |= mask` 是读—改—写，可能被中断打断。
BSRR 用一次写完成置位/复位，正好对应数字电路的“单 bit 控制”。

### 3. 中断来自“异步事件进入同步系统”

外部事件相对 CPU 时钟是异步的，触发器同步、边沿检测、优先级仲裁之后，才变成 CPU 能处理的异常。
因此驱动里的中断处理不是“立即执行函数”这么简单，还涉及同步、屏蔽、共享和恢复。

## 从裸机驱动到 Linux 驱动

| 裸机 C | Linux 驱动 |
|---|---|
| 直接写寄存器地址 | `ioremap` + I/O 访问函数 |
| 自己管理时钟和引脚 | 时钟框架、pinctrl、GPIO 子系统 |
| 手动开关中断 | `request_irq`、中断处理函数 |
| 轮询完成标志 | completion、IRQ、DMA completion |
| 启动时初始化一次 | probe/remove、电源管理、设备树 |

## Notes

读第 3、6、9 章时，把每个数字模块都问三遍：

1. 它有哪些寄存器，对应哪些状态和控制信号？
2. 哪些操作必须保持原子或满足时序？
3. 裸机与 Linux 分别由谁负责这些约束？
