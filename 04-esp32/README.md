# 04-esp32 —— 《ESP32-C3 物联网工程开发实战》配套笔记

> **freestanding 路径 · 硬件平台支线**：STM32 主线四站把「从零造一个能跑 RTOS 的系统」讲透了，
> ESP32 这条不重来一遍，只补它独有的东西——Wi-Fi / BLE / ESP-IDF 生态。
> 全路径主线见[仓库顶层 README](../README.md)。
>
> 状态：✅ **73 篇逐节笔记骨架已建**（2026-12-03，按书目录全覆盖 15 章；2026-12-19 起三合一为 20 篇合并笔记）。
> ⚠️ **笔记性质**：按书的**目录框架** + ESP-IDF 官方文档整理，**未逐章精读原书、未在真机运行**。
> 这是「概念地图」不是「读书实录」——每篇的技术内容来自公开文档与通用原理，不含实测数据。
> ESP32-C3 开发板在采购清单里，上板后要把实测结果回填进来。

## 配套教材

| 项 | 内容 |
|---|---|
| 书名 | **《ESP32-C3 物联网工程开发实战》** |
| 作者 | 乐鑫科技（芯片原厂官方作品） |
| 出版 | 电子工业出版社，2022-09 |
| ISBN | 9787121442971 |
| 篇幅 | 388 页，定价 ¥98 |
| 目录来源 | [出版社页面](https://phei.com.cn/module/goods/wssd_content.jsp?bookid=61235) · [知网书店](https://book.cnki.net/book?id=1108646&source=xinke_isbn) · [天珑书店](https://www.tenlong.com.tw/products/9787121442971) |
| 权威资料 | **ESP-IDF 官方文档**（docs.espressif.com）—— API 行为以它为准；[中文翻译版](https://esp-idf-zh.readthedocs.io/)非官方、可能滞后 |

## 这一层要解决什么

一个判断，三块内容：

> **RTOS 是软件、能跨芯片；STM32 学原理，ESP32 做项目——概念层只学一次。**

| 部分 | 导航 | 内容 |
|---|---|---|
| 导读 | [00-intro/](00-intro/README.md) | [00.1 分工篇](00-intro/00.1-ESP32与STM32的分工.md)：为什么能跨芯片、Android 走另一条路 |
| 正文 | 下面 15 章 | 按书目录逐节笔记，每节一篇 |

## 全书导航（15 章 · 73 节）

### 第 1 篇 准备篇

| 章 | 导航 | 节数 | 一句话 |
|---|---|---|---|
| ch01 | [01-iot-basics/](01-iot-basics/README.md) | 2 | 物联网三层体系与智能家居场景 |
| ch02 | [02-iot-project/](02-iot-project/README.md) | 3 | 设备/App/云三模块与智能照明工程全貌 |
| ch03 | [03-rainmaker-intro/](03-rainmaker-intro/README.md) | 5 | RainMaker 云方案：Claiming、代理、云后端、客户端 |
| ch04 | [04-dev-environment/](04-dev-environment/README.md) | 5 | ESP-IDF 版本/安装/构建系统与 Blink 全流程 |

### 第 2 篇 硬件与驱动开发篇

| 章 | 导航 | 节数 | 一句话 |
|---|---|---|---|
| ch05 | [05-hardware-design/](05-hardware-design/README.md) | 4 | 最小系统六要素与模组/射频/供电设计 |
| ch06 | [06-driver-development/](06-driver-development/README.md) | 6 | LED/PWM/NVS/按键驱动 |

### 第 3 篇 无线通信与控制篇

| 章 | 导航 | 节数 | 一句话 |
|---|---|---|---|
| ch07 | [07-wifi-connection/](07-wifi-connection/README.md) | 6 | Wi-Fi 基础、配网、esp_wifi 编程；BLE 见 [7.2 蓝牙基础知识](07-wifi-connection/7.1~7.3-Wi-Fi基础知识-蓝牙基础知识-Wi-Fi配网.md#72-蓝牙基础知识)（已补完整协议骨架）→ [04.5 BLE 专书](../04.5-ble-protocol/README.md)（独立成书） |
| ch08 | [08-local-control/](08-local-control/README.md) | 6 | 本地发现与 TCP/HTTP/UDP/CoAP 协议 |
| ch09 | [09-cloud-control/](09-cloud-control/README.md) | 5 | MQTT 协议与安全、RainMaker 远程控制 |
| ch10 | [10-app-development/](10-app-development/README.md) | 8 | Android/iOS 工程与 RainMaker SDK 接入 |
| ch11 | [11-firmware-ota/](11-firmware-ota/README.md) | 4 | 分区表、OTA 原理、回滚与防回滚 |

### 第 4 篇 优化与量产篇

| 章 | 导航 | 节数 | 一句话 |
|---|---|---|---|
| ch12 | [12-power-lowpower/](12-power-lowpower/README.md) | 5 | 动态调频、三种睡眠与功耗调试 |
| ch13 | [13-security/](13-security/README.md) | 6 | Flash/NVS 加密、Secure Boot、量产安全 |
| ch14 | [14-mass-production/](14-mass-production/README.md) | 4 | 量产烧录、产测与量产数据 |
| ch15 | [15-insights/](15-insights/README.md) | 4 | Coredump 上报与远程诊断 |

## 和主线其他书的关系

| 目录 | 它回答什么 | 和 ESP32 的关系 |
|---|---|---|
| [00 电路](../00-circuit-analysis/README.md) · [00.5 数电](../00.5-digital-logic/README.md) · [00.7 模电](../00.7-analog-electronics/README.md) | 硬件地基：0/1 之前的物理层、位与门、连续信号 | ESP32 同样吃这套（上拉/限流/退耦/ADC），不重学 |
| [01-stm32](../01-stm32/README.md) | 从零造系统：寄存器、链接脚本、调度器接缝 | 概念层在这里学透，ESP32 不重复 |
| [02-freertos](../02-freertos/README.md) | 调度器机制：任务/队列/信号量/中断 | ESP-IDF 的 FreeRTOS 是它的定制 fork |
| [03-zephyr](../03-zephyr/README.md) | 工程化 RTOS：devicetree/Kconfig/west | Zephyr 也支持 ESP32 与 BLE，是另一条路 |
| **04-esp32**（本层） | 联网 SoC 生态：Wi-Fi/BLE/MQTT/ESP-IDF | 把主线四站的概念拿来做项目 |

## 为什么单独占一层，而不是塞进 01-stm32

- **架构不同**：STM32 是 Cortex-M；ESP32 家族有 Xtensa（经典款/S3）也有 RISC-V（C3/C6）。工具链、启动、移植层都不一样，放进 `01-stm32/` 会搅乱「篇号 = 书章号」的命名规则。
- **软件栈不同**：STM32 用 clang + ld.lld 从零搭；ESP32 用乐鑫的 ESP-IDF（内置改过的 FreeRTOS）。两套构建体系。
- **定位不同**：01-stm32 是**原理图**（从零造），04-esp32 是**项目图**（联网产出）。顶层 README 实验 2 就是这一层的产出位。

## 待补（上板后回填）

- ⬜ 把「未在真机运行」的标注替换为实测数据：Wi-Fi 连接日志、MQTT 上云耗时、OTA 升级实拍
- ⬜ BLE 实测（[04.5 专书](../04.5-ble-protocol/README.md) 4.7 一周清单）：ESP32-C3 烧本仓 `labs/01-nimble-peripheral` → nRF Connect 扫/连/读写/Notify；核对 ESP-IDF 版本、日志、MTU、配对与重连行为
- ⬜ README 实验 2：F103 采集 → UART 帧 → ESP32 MQTT 上云，串成完整项目故事
- ⬜ 逐篇核对 ESP-IDF 版本差异（书基于 2022 年版本，当前版本 API 可能有变）

## 写作规范（与 01-stm32 / freertos / zephyr 一致）

- 一个二级小节 = 一篇，文件名 `X.Y-小节名.md`，首行标题 `# X.Y 小节名`
- 三级小节不单独开文件，作为所属篇的 `###` 标题
- 每篇固定体例：这一节讲什么 → 先用人话说一遍 → 首见术语表 → 要点 → 常见说法/实际 → 要点回顾 → 坑点速查 → 衔接 → 代码自测
- 未实测的代码一律标「未在真机运行」
