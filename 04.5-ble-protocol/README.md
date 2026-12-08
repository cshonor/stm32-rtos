# 04.5 · BLE 低功耗蓝牙协议（Bluetooth Low Energy）

> **freestanding 路径 · ESP32 支线的协议专书**：`04-esp32` 讲“怎么用 ESP32 做联网项目”，
> BLE 只占 7.2 一节；BLE 本身是一整套**协议模型 + 状态机 + 安全 + 调试方法**，
> 因此单独成一本与 `04-esp32` 平级的书。
> 全路径主线见[仓库顶层 README](../README.md#这是一条-freestanding-学习路径)。

> **状态**：✅ **12 篇正文 + 1 个完整 NimBLE 实验工程**已写（2026-12-08）。
> 覆盖范围与分层、GAP、GATT、从机流程、学习路线、资源、一周练习、GATT 表设计、
> 应用帧、安全、MTU/长数据、完整实现、nRF Connect 排错。
> ⚠️ **ESP32-C3 真机未跑**：代码按 ESP-IDF v6.1.1 官方 API 与源码静态核对；
> 串口日志、配对、MTU、功耗和抓包均为待验证项，文中不伪造实测数据。

## 为什么单独成书（和 04-esp32 的关系）

| | `04-esp32/` | `04.5-ble-protocol/`（本书） |
|---|---|---|
| 定位 | ESP32 平台支线：Wi-Fi / MQTT / ESP-IDF 生态 | **BLE 协议与工程实现** |
| BLE 内容 | 7.2 保留短存根并指向本书 | 12 篇正文完整展开 + 可烧录工程 |
| 视角 | 这块板怎么接进项目 | BLE 是什么、怎么设计、怎么调试 |
| 关系 | [7.2 蓝牙基础](../04-esp32/07-wifi-connection/7.2-蓝牙基础知识.md) 是入口 | 概念在本书讲透，项目用法回 04-esp32 看配网/本地控制 |

## 全书索引（12 篇，一颗二级小节一个文件）

| 编号 | 小节 | 讲什么 | 状态 |
|---|---|---|---|
| 4.1 | [BLE 的范围与分层](4.1-BLE的范围与分层.md) | BR/EDR vs BLE、GAP/GATT/ATT/SMP 关系、应用边界 | ✅ |
| 4.2 | [GAP 设备角色与连接](4.2-GAP设备角色与连接.md) | 广播、扫描、连接参数单位与约束 | ✅ |
| 4.3 | [GATT 服务与特征值](4.3-GATT服务与特征值.md) | UUID、属性、CCCD、Notify/Indicate、handle | ✅ |
| 4.4 | [从机完整工作流程](4.4-从机完整工作流程.md) | 初始化、sync、广播、连接、订阅、断开重广播 | ✅ |
| 4.5 | [学习顺序与两条路线](4.5-学习顺序与两条路线.md) | Arduino / ESP-IDF、Bluedroid / NimBLE | ✅ |
| 4.6 | [资源地图四类](4.6-资源地图四类.md) | 官方文档、例程、工具、书籍课程 | ✅ |
| 4.7 | [一周练习清单](4.7-一周练习清单.md) | D1–D7 从最小闭环到安全与排错 | ✅ 计划，未实跑 |
| 4.8 | [GATT 表设计与应用层帧格式](4.8-GATT表设计与应用层帧格式.md) | 接口拆分、字节序、帧头、序号、CRC、分片 | ✅ |
| 4.9 | [配对绑定与安全](4.9-配对绑定与安全.md) | Pairing/Bonding/Encryption/MITM、Just Works/Passkey | ✅ |
| 4.10 | [MTU 长数据与应用层分片](4.10-MTU长数据与应用层分片.md) | ATT MTU、DLE、Prepare Write、Notify 分片 | ✅ |
| 4.11 | [完整 NimBLE 外设实现](4.11-完整NimBLE外设实现.md) | 完整 C 工程、CMake、GATT 表、周期 Notify | ✅ 静态核对，未实跑 |
| 4.12 | [nRF Connect 验证与排错](4.12-nRFConnect验证与排错.md) | 六层验证法、排错矩阵、证据记录 | ✅ |

## 配套实验

### [01 · NimBLE 外设：自定义 GATT + 周期 Notify](labs/01-nimble-peripheral/README.md)

完整 ESP-IDF 工程，功能：

- ESP32-C3 每 100 ms 广播；
- 自定义 128 bit Service；
- 1 字节 Command 写虚拟 LED；
- 4 字节小端 Telemetry 读/通知；
- CCCD 订阅状态跟踪；
- 断开自动重广播；
- Bonding + Secure Connections + Just Works。

```text
04.5-ble-protocol/
├── README.md
├── 4.1-…md … 4.12-…md       ← 12 篇正文平铺
└── labs/
    └── 01-nimble-peripheral/ ← 完整 ESP-IDF 工程
        ├── CMakeLists.txt
        ├── sdkconfig.defaults
        └── main/
            ├── main.c
            ├── gatt_svr.c
            └── gatt_svr.h
```

## 每篇体例

沿用 `01-stm32` 规范：

```text
这一节讲什么
→ 先用人话说一遍（铺垫 + 术语表）
→ 要点
→ 坑点速查
→ HFT / 嵌入式关联
→ 衔接
→ 代码自测 / 折叠 Q&A
```

实战篇不再只贴“看起来对”的片段：要么给出完整程序，要么直接链接到 `labs/` 中的完整工程。

## 前置 / 后续

- **前置**：[ESP32 与 STM32 的分工](../04-esp32/00-intro/00.1-ESP32与STM32的分工.md)、
  [UART 板级定位](../01-stm32/23-uart-protocol-comparison/23.1-UART的板级定位.md)（对比字节流与帧协议）。
- **后续**：[Wi-Fi 配网](../04-esp32/07-wifi-connection/7.3-Wi-Fi配网.md)、
  [本地控制](../04-esp32/08-local-control/8.5-实战基于ESP-IDF组件实现智能灯本地控制模块.md)。

## 技术债（上板后回填）

- ⬜ ESP32-C3 编译、烧录、扫描、连接、读写、Notify；
- ⬜ 真实串口日志与 nRF Connect 截图；
- ⬜ 断开重连后的 CCCD 行为；
- ⬜ MTU 交换、DLE 与长传；
- ⬜ 配对、绑定、重启后持久化；
- ⬜ nRF Sniffer 抓广播/连接/配对包；
- ⬜ 广播间隔与连接参数对电流的影响。
