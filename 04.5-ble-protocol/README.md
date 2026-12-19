# 04.5 · BLE 低功耗蓝牙协议

> **freestanding 路径 · ESP32 支线的协议专书**。主线不再按“概念 + 工程清单”拼凑，
> 而是以 Robin Heydon《低功耗蓝牙开发权威指南》的章号为主线，逐章逐节整理；
> ESP-IDF / NimBLE 文档负责把协议概念落到 ESP32-C3 的 API 和实验上。
>
> **当前状态**：第 1–3 章逐节正文已写（2026-12-19 起 ch01–ch04 编号小节三合一为 9 篇合并笔记）；**ch04–ch15 共 12 章已全部补「本章通讲」**（`X.0`，逐条答完骨架里的「本章要回答」）；`X.0` 不冒充原书某一小节，逐节拆篇后续按原书目录补齐。
> 现有 `4.1`–`4.12` 保留为 **ESP32 工程补编**，不是原书章节；实验保留在 `labs/`。
> ⚠️ ESP32-C3 真机未跑，文中不把静态核对写成实测。

## 配套教材

| 角色 | 资料 | 怎么用 |
|---|---|---|
| **主线教材** | **《低功耗蓝牙开发权威指南》**，Robin Heydon 著，陈灿峰、刘嘉译，机械工业出版社 2014，ISBN 9787111469216；英文原版 *Bluetooth Low Energy: The Developer's Handbook* | 章节号、协议概念、控制器/主机/应用三层关系以它为主线 |
| 平台实现 | [ESP-IDF Bluetooth API](https://docs.espressif.com/projects/esp-idf/zh_CN/stable/esp32/api-reference/bluetooth/index.html) | NimBLE / Bluedroid 的 API、事件、配置项以当前版本文档为准 |
| 规范查证 | [Bluetooth SIG 规范](https://www.bluetooth.com/specifications/specs/) | 书是 2013 年体系，BLE 5 的 2M、Coded PHY、Extended Advertising 等须回规范与芯片手册核对 |
| ESP32 工程补充 | 乐鑫《ESP32-C3 物联网工程开发实战》 | 它是物联网工程书，不是 BLE 协议专著；只作配网、低功耗和量产视角补充 |

## 章节导航（原书章号）

| 章 | 原书主题 | 笔记目录 | 状态 |
|---|---|---|---|
| ch01 | 什么是低功耗蓝牙 | [ch01-what-is-ble](ch01-what-is-ble/README.md) | ✅ 3 节 |
| ch02 | 基本概念 | [ch02-basic-concepts](ch02-basic-concepts/README.md) | ✅ 11 节 |
| ch03 | 低功耗蓝牙的体系结构 | [ch03-architecture](ch03-architecture/README.md) | ✅ 4 节 |
| ch04 | 新的使用模型 | [ch04-usage-models](ch04-usage-models/README.md) | 🟡 [4.0 通讲](ch04-usage-models/4.0-使用模型与网关核心机制.md) |
| ch05 | 物理层 | [ch05-physical-layer](ch05-physical-layer/README.md) | 🟡 [5.0 通讲](ch05-physical-layer/5.0-物理层核心机制.md) |
| ch06 | 直接测试模式 | [ch06-direct-test-mode](ch06-direct-test-mode/README.md) | 🟡 [6.0 通讲](ch06-direct-test-mode/6.0-直接测试模式核心机制.md) |
| ch07 | 链路层 | [ch07-link-layer](ch07-link-layer/README.md) | 🟡 [7.0 通讲](ch07-link-layer/7.0-链路层核心机制.md) |
| ch08 | 主机/控制器接口 | [ch08-hci](ch08-hci/README.md) | 🟡 [8.0 通讲](ch08-hci/8.0-HCI主机控制器接口核心机制.md) |
| ch09 | L2CAP | [ch09-l2cap](ch09-l2cap/README.md) | 🟡 [9.0 通讲](ch09-l2cap/9.0-L2CAP核心机制.md) |
| ch10 | 属性、ATT 与 GATT | [ch10-attributes](ch10-attributes/README.md) | 🟡 [10.0 通讲](ch10-attributes/10.0-属性ATT与GATT核心机制.md) |
| ch11 | 安全 | [ch11-security](ch11-security/README.md) | 🟡 [11.0 通讲](ch11-security/11.0-安全核心机制.md) |
| ch12 | GAP | [ch12-gap](ch12-gap/README.md) | 🟡 [12.0 通讲](ch12-gap/12.0-GAP核心机制.md) |
| ch13 | 中央设备 | [ch13-central](ch13-central/README.md) | 🟡 [13.0 通讲](ch13-central/13.0-中央设备核心机制.md) |
| ch14 | 外围设备 | [ch14-peripheral](ch14-peripheral/README.md) | 🟡 [14.0 通讲](ch14-peripheral/14.0-外围设备核心机制.md) |
| ch15 | 测试和质量鉴定 | [ch15-testing](ch15-testing/README.md) | 🟡 [15.0 通讲](ch15-testing/15.0-测试与质量鉴定核心机制.md) |

## 每篇体例

与 `01-stm32`、`02-freertos`、`03-zephyr` 一致：

```text
这一节讲什么
→ 先用人话说一遍
→ 首见术语表
→ 原书核心内容
→ ESP32 / NimBLE 对应
→ C 语言与 API 解释
→ 坑点速查
→ 代码自测 / 折叠 Q&A
→ 衔接
```

`X.0` 篇是**本章通讲**：把该章原书小节的主干合并成一篇、逐条答完章节 README 里的问题，不冒充原书某一小节；逐节拆篇后续补。

## ESP32 工程补编（保留，不冒充原书章节）

| 编号 | 内容 |
|---|---|
| 4.1 | [BLE 的范围与分层](4.1~4.3-BLE的范围与分层-GAP设备角色与连接-GATT服务与特征值.md#41-ble-的范围与分层) |
| 4.2 | [GAP 设备角色与连接](4.1~4.3-BLE的范围与分层-GAP设备角色与连接-GATT服务与特征值.md#42-gap-设备角色与连接) |
| 4.3 | [GATT 服务与特征值](4.1~4.3-BLE的范围与分层-GAP设备角色与连接-GATT服务与特征值.md#43-gatt-服务与特征值) |
| 4.4 | [从机完整工作流程](4.4~4.6-从机完整工作流程-学习顺序与两条路线-资源地图四类.md#44-从机完整工作流程) |
| 4.5 | [学习顺序与两条路线](4.4~4.6-从机完整工作流程-学习顺序与两条路线-资源地图四类.md#45-学习顺序与两条路线) |
| 4.6 | [资源地图四类](4.4~4.6-从机完整工作流程-学习顺序与两条路线-资源地图四类.md#46-资源地图四类) |
| 4.7 | [一周练习清单](4.7~4.9-一周练习清单-GATT表设计与应用层帧格式-配对绑定与安全.md#47-一周练习清单) |
| 4.8 | [GATT 表设计与应用层帧格式](4.7~4.9-一周练习清单-GATT表设计与应用层帧格式-配对绑定与安全.md#48-gatt-表设计与应用层帧格式) |
| 4.9 | [配对绑定与安全](4.7~4.9-一周练习清单-GATT表设计与应用层帧格式-配对绑定与安全.md#49-配对绑定与安全) |
| 4.10 | [MTU 长数据与应用层分片](4.10~4.12-MTU长数据与应用层分片-完整NimBLE外设实现-nRFConnect验证与排错.md#410-mtu长数据与应用层分片) |
| 4.11 | [完整 NimBLE 外设实现](4.10~4.12-MTU长数据与应用层分片-完整NimBLE外设实现-nRFConnect验证与排错.md#411-完整-nimble-外设实现) |
| 4.12 | [nRF Connect 验证与排错](4.10~4.12-MTU长数据与应用层分片-完整NimBLE外设实现-nRFConnect验证与排错.md#412-nrf-connect-验证与排错) |

## 配套实验

- [01 · NimBLE 外设：自定义 GATT + 周期 Notify](labs/01-nimble-peripheral/README.md)

实验目录不删除、不改逻辑；笔记只负责把代码、协议和硬件关系讲清楚。
