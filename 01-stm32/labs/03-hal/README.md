# 03-hal —— 轨道三：ST 官方 HAL

> **定位**：三条轨道的第三条。前两条（`01-bare-metal` 手写寄存器、`02-libopencm3`
> 社区薄封装）打完底之后，这里用 **ST 官方 HAL** 把同样的功能再写一遍——
> 这是最"工程"的写法：CubeMX 生成、代码最厚、但 ST 全家桶（CubeIDE/中间件/例程）都围它转。
>
> 平台：NUCLEO-F103RB（与轨道二相同，方便对照）
> 许可：HAL 属 **BSD-3**（比 libopencm3 的 LGPL-3.0 宽松，静态链接无开源义务）

## 先说清 HAL 是什么（以及 libopencm3 算不算）

> 补这一节是因为三条轨道的差别全挂在"抽象层"这三个字上，
> 但仓库之前只说了"薄封装 / 厚封装"，没正面定义过 HAL。
> 下面是**通用定义 + 本仓实测口径校准**，不是照抄某本书。

### 先用人话说一遍

**HAL（Hardware Abstraction Layer，硬件抽象层）= 一套统一 API，把寄存器、外设、引脚这些硬件细节藏在下面。**
上层只调 API、传参数（波特率多少、用哪个引脚），不直接写寄存器。
像开车只踩油门和方向盘，不用管节气门开度是多少度。

| 层 | 你写什么 | 谁记得寄存器地址 |
|---|---|---|
| 轨道一 裸机 | `GPIOA_CRL = ...` 自己算位 | 你 |
| 轨道二 libopencm3 | `gpio_set(GPIOA, GPIO5)` | 库（薄封装，一层） |
| 轨道三 ST HAL | `HAL_GPIO_WritePin(...)` | 库（厚封装，句柄 + 回调） |

### 为什么要这层：换芯片才是兑现点

平时多一层 API 看不出好处，**换料时才兑现**：业务逻辑理论上只改适配层，不必重写一遍。
现实驱动就是**缺芯**——同一颗 MCU 买不到，换同系列不同型号、或换兼容替代料，
有这层，业务代码能少动甚至不动。

### 常见说法 / 实际是什么

| 常见说法 | 实际是什么 |
|---|---|
| "libopencm3 就是面向 Cortex 的 HAL" | 广义上都算"硬件抽象"，但本仓**刻意分开**：libopencm3 是**薄封装外设库**（一层，≈ 给寄存器包了函数），ST HAL 是**厚封装**（句柄、MSP 回调、CubeMX 生成）。顶层 README 写的就是"libopencm3（≠ HAL）" |
| "换不同厂商 Cortex 芯片只改适配层，业务代码不用重写" | 这是**目标**，不是 libopencm3 的**现状**：它按芯片家族分目录（`stm32/f1`、`stm32/f4`、`lpc43xx`…），换系列要改头文件路径、重编对应家族的 `.a`、重配时钟——见[顶层 README 的 F407 接入步骤](../../../README.md)。把"换芯片业务不动"做得接近可用的是 **ST HAL（同系列内）** 和 **Zephyr 的 device API + devicetree**（差异挪进描述文件，见 [9.5 三种抽象层级](../../../03-zephyr/09-devicetree/9.1~9.5-dts语法复习与Zephyr特有部分-从dts到C-app.overlay实战-SPII2C驱动实例解剖-与Linux设备树的对照表.md#95-与-linux-设备树的对照表以及与-01-stm32-手写寄存器的收尾)） |
| "用了 HAL 就不用懂寄存器" | 调试时还是要懂：`HAL_GPIO_TogglePin` 底下写的还是 BSRR——三条轨道能对账，底气就在这 |

### 首见术语表

| 术语 | 一句话 |
|---|---|
| HAL | 硬件抽象层：统一 API 藏硬件细节，上层传参、不碰寄存器 |
| LL | Low-Layer，ST 的薄封装层，介于 HAL 与寄存器之间 |
| MSP | MCU Support Package：HAL 里放时钟 / 引脚初始化的回调文件 |
| 移植层 / port | 和具体芯片绑定、被上层隔离的那一小撮适配代码 |

## 为什么要单独一条轨道

| | 01-bare-metal | 02-libopencm3 | 03-hal（本轨道） |
|---|---|---|---|
| 抽象层 | 无（直写寄存器） | 薄封装，一层 | 厚封装，多层（HAL → LL 可选 → 寄存器） |
| 点一个灯 | ~10 行 | `gpio_toggle()` 一行 | `HAL_GPIO_TogglePin()` 一行 + `HAL_Init/MSP/`一堆回调框架 |
| 代码归属 | 全自己写 | 社区库，可通读 | ST 生成/维护，基本当黑盒 |
| 学习价值 | 懂硬件 | 懂"库怎么封装寄存器" | 懂"工程里为什么到处是 HAL" |

三条轨道做同一件事时互相**可对账**：`01` 知道 BSRR 是什么，`02` 知道 `gpio_toggle`
最后写成 `BSRR = ((ODR & gpios) << 16) | (~ODR & gpios)`，`03` 回答"HAL_GPIO_TogglePin
底下是不是也是这个"。（ spoiler：是，实测源码在 `Drivers/STM32F1xx_HAL_Driver/`。）

## 计划实验（与轨道二一一对照）

| # | 实验 | 对照轨道二 |
|---|---|---|
| 1 | `blink-hal`：`HAL_GPIO_TogglePin` 点 PA5 | 02-libopencm3/blink |
| 2 | UART printf（`HAL_UART_Transmit` + retarget） | 04-uart-printf |
| 3 | 同功能三版对比：行数 / 镜像大小 / 可读性 | 见下 |

每个实验固定输出一张"三轨对照表"：代码行数、`.text` 大小、反汇编里最终碰了哪个寄存器。

## 引库方式（未做，等实验 1 启动时）

```bash
# 库源码是 STM32CubeF1 仓库（含 HAL + CMSIS + 例程，约 1GB 历史）
git submodule add https://github.com/STMicroelectronics/STM32CubeF1.git third_party/STM32CubeF1
# 只需要 Drivers/STM32F1xx_HAL_Driver 与 Drivers/CMSIS，可评估浅克隆或 sparse-checkout
```

Makefile 侧不需要 libopencm3 那套 genlink 魔法：HAL 直接带 `arm-gcc` 的编译约定，
自建 `startup_stm32f103xb.s` + `STM32F103RBTX_FLASH.ld`（都在 CubeF1 里现成提供）。

## 状态

- ⬜ 库源码未引入（git submodule，等实验 1）
- ⬜ blink-hal 未开始
