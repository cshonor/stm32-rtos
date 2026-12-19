# 第 1 章 · 什么是低功耗蓝牙

> 原书第 1 章。先回答“BLE 为什么存在、设备有哪些类型、该用什么词描述它”，
> 不急着写 ESP-IDF 代码。没有这一层，后面的 GAP、GATT、连接参数都会变成名词堆砌。

## 本章导航

| 小节 | 内容 |
|---|---|
| [1.1 设备类型](1.1~1.3-what-is-ble.md#11-设备类型) | 单模、双模、BLE-only 与经典蓝牙设备 |
| [1.2 设计目标](1.1~1.3-what-is-ble.md#12-设计目标) | 低功耗、低成本、少内存、短连接模型 |
| [1.3 术语](1.1~1.3-what-is-ble.md#13-术语) | Controller、Host、Profile、Service、Characteristic 等词先钉住 |

## 学完这一章要能回答

- BLE 为什么不是“把经典蓝牙功耗调低”这么简单？
- ESP32-C3 是 BLE-only 还是双模？
- 协议栈里的 Controller 和 Host 分别负责什么？
- 后面反复出现的 Service、Characteristic、Client、Server 是什么关系？
