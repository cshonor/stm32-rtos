# 第6章 驱动开发

> LED/PWM/NVS/按键驱动，从外设 API 到工程驱动

⚠️ 本章笔记按书目录框架 + ESP-IDF 官方文档整理，**未逐章精读原书、未在真机运行**。

## 只看这一页（速览）

**主线一句话：** LED/PWM/NVS/按键驱动，从外设 API 到工程驱动

| 小节 | 标题 | 原书页 |
|---|---|---|
| [6.1](6.1~6.3-driver-development.md#61-驱动开发过程) | 驱动开发过程 | p70 |
| [6.2](6.1~6.3-driver-development.md#62-esp32-c3-外设应用) | ESP32-C3 外设应用 | p71 |
| [6.3](6.1~6.3-driver-development.md#63-led-驱动基础) | LED 驱动基础 | p72 |
| [6.4](6.4~6.6-driver-development.md#64-led-调光驱动开发) | LED 调光驱动开发 | p78 |
| [6.5](6.4~6.6-driver-development.md#65-实战智能照明工程中的驱动开发) | 实战：智能照明工程中的驱动开发 | p84 |
| [6.6](6.4~6.6-driver-development.md#66-本章总结) | 本章总结 | p89 |

## 衔接

- [04-esp32 顶层 README](../README.md)：本层定位与全书导航。
- [00.1 ESP32 与 STM32 的分工](../00-intro/00.1-ESP32与STM32的分工.md)：RTOS 是软件、能跨芯片。
