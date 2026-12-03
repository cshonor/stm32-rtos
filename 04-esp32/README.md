# 04-esp32 —— ESP32 平台笔记（STM32 主线的接力，不是重学一遍）

> **freestanding 路径 · 硬件平台支线**：STM32 那三站把「从零造一个能跑 RTOS 的系统」讲透了，
> ESP32 这条不重来一遍，只补它独有的东西——Wi-Fi / BLE / ESP-IDF 生态。
> 全路径主线见[仓库顶层 README](../README.md)。
>
> 状态：🚧 **起步**（目前只有概念篇一篇，标注「未在真机运行」；ESP32-C3 开发板在采购清单里，
> 实测数据待上板后补）。这不是一本书的逐章笔记，是**平台对照 + 项目产出**的补充位。

## 这一层要解决什么

一个判断，三块内容：

> **RTOS 是软件、能跨芯片；STM32 学原理，ESP32 做项目——概念层只学一次。**

| 篇 | 主题 | 一句话 |
|---|---|---|
| [1.1](1.1-ESP32与STM32的分工.md) | ESP32 与 STM32 的分工 | RTOS 能跑的边界在哪、ESP32 家族各是什么内核、Android 为什么走另一条路、两块板子各学什么 |

## 为什么单独占一层，而不是塞进 01-stm32

- **架构不同**：STM32 是 Cortex-M；ESP32 家族有 Xtensa（经典款/S3）也有 RISC-V（C3/C6）。
  工具链、启动、移植层都不一样，放进 `01-stm32/` 会搅乱「篇号 = 书章号」的命名规则。
- **软件栈不同**：STM32 用 clang + ld.lld 从零搭；ESP32 用乐鑫的 ESP-IDF（内置改过的 FreeRTOS）。
  这是两套构建体系，不是同一章的续篇。
- **定位不同**：01-stm32 是**原理图**（从零造），04-esp32 是**项目图**（联网产出）。
  顶层 README 实验 2（F103 采集 → UART 发帧 → ESP32 MQTT 上云）就是这一层的产出位。

## 和主线其他三本书的关系

| 目录 | 它回答什么 | 和 ESP32 的关系 |
|---|---|---|
| [01-stm32](../01-stm32/README.md) | 从零造系统：寄存器、链接脚本、调度器接缝 | 概念层在这里学透，ESP32 不重复 |
| [02-freertos](../02-freertos/README.md) | 调度器机制：任务/队列/信号量/中断 | ESP-IDF 的 FreeRTOS 是它的定制 fork |
| [03-zephyr](../03-zephyr/README.md) | 工程化 RTOS：devicetree/Kconfig/west | Zephyr 也支持 ESP32 与 BLE，是另一条路 |
| **04-esp32**（本层） | 联网 SoC 生态：Wi-Fi/BLE/MQTT/ESP-IDF | 把前三站的概念拿来做项目 |

## 后续（待补）

- ⬜ ESP32-C3 上板实测：`idf.py build flash monitor`，双核/单核差异、FreeRTOS SMP 验证
- ⬜ MQTT 上云实验：F103 采集 → UART 帧 → ESP32 上云，串成完整项目故事
- ⬜ ESP-IDF vs 原生 FreeRTOS 的 API 差异速查
