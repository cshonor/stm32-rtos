# 01 · NimBLE 外设：自定义 GATT + 周期 Notify

> 状态：**代码已按 ESP-IDF v6.1.1 / NimBLE API 静态核对，未在 ESP32-C3 真机编译、烧录或抓包**。
> 本仓尚未记录该实验的真机日志；下面所有“预期日志”都是验收标准，不是实测输出。

## 这个实验解决什么

把 [4.4 从机完整工作流程](../../4.4~4.6-从机完整工作流程-学习顺序与两条路线-资源地图四类.md#44-从机完整工作流程) 到 [4.11 完整 NimBLE 外设实现](../../4.10~4.12-MTU长数据与应用层分片-完整NimBLE外设实现-nRFConnect验证与排错.md#411-完整-nimble-外设实现)
之间的概念变成一个能烧录的工程：

- ESP32-C3 作为 GAP peripheral，每 100 ms 广播一次；
- 提供一个自定义 128 bit GATT service；
- 手机写 1 字节命令，切换板上的“虚拟 LED”状态；
- 手机订阅 telemetry 特征值后，每秒收到一个 4 字节小端计数器；
- 断开连接后自动重新广播；
- 默认启用 Bonding + Secure Connections + Just Works，但普通 GATT 访问不强制配对。

> “虚拟 LED”不绑定具体板载引脚，避免 C3 开发板 LED 引脚差异。真实项目里把 `g_led_state`
> 接到 `gpio_set_level()` 即可。

## 文件

```text
01-nimble-peripheral/
├── CMakeLists.txt          # ESP-IDF 工程入口
├── sdkconfig.defaults      # 启用 NimBLE，限制单连接
├── main/
│   ├── CMakeLists.txt
│   ├── main.c              # NVS、栈初始化、广播、GAP 事件、周期任务
│   ├── gatt_svr.c          # Service / Characteristic / 访问回调
│   └── gatt_svr.h
└── README.md
```

## GATT 表

Service UUID：`12345678-1234-5678-1234-56789abcdef0`

| Characteristic | UUID 尾号 | 属性 | 数据格式 | 用途 |
|---|---|---|---|---|
| Command | `...def1` | Write / Write Without Response | 1 字节，bit0 = LED | 手机下发命令 |
| Telemetry | `...def2` | Read / Notify | 4 字节，小端 `uint32_t` | 每秒计数器 |
| State | `...def3` | Read | 1 字节，bit0 = LED | 读回虚拟 LED 状态 |

Telemetry 的 CCCD 由 NimBLE 在声明 `BLE_GATT_CHR_F_NOTIFY` 时自动创建，应用不需要手工再造一个“订阅开关特征值”。

## 构建与烧录

前置：ESP-IDF v6.1.1、ESP32-C3 开发板、USB 数据线。先确认 `idf.py --version` 与串口设备名。

```bash
cd 04.5-ble-protocol/labs/01-nimble-peripheral

idf.py set-target esp32c3
idf.py menuconfig     # 检查 Bluetooth -> NimBLE 已启用
idf.py build
idf.py -p /dev/cu.usbmodemXXXX flash monitor
```

退出 monitor：`Ctrl-]`。

如果本机 ESP-IDF 不是 v6.1.1，先对照本地 `examples/bluetooth/nimble/bleprph`：
API 名称、`ble_hs_cfg` 字段、`ble_gap_adv_params.itvl_min/max` 的单位都可能随版本变化。
**不要把其他版本的报错直接套到这份代码上。**

## 用 nRF Connect for Mobile 验收

1. 打开 nRF Connect，开始扫描，应看到 `wzp-ble-sensor`。
2. 连接设备，展开服务 `12345678-1234-5678-1234-56789abcdef0`。
3. 找到 Command（`...def1`），写一个字节 `01`，再写 `00`。
4. 找到 State（`...def3`），读取：应先得到 `01`，再得到 `00`。
5. 找到 Telemetry（`...def2`），打开 Notify（CCCD 写 `01 00`）。
6. 观察每秒收到 4 字节值；按小端解析，例如 `01 00 00 00` = 1，`02 00 00 00` = 2。
7. 手动断开连接，重新扫描，设备应再次出现。

## 预期串口日志（不是实测）

```text
I (xxx) ble_demo: NimBLE host task started
I (xxx) ble_demo: device address:
I (xxx) ble_demo: xx:xx:xx:xx:xx:xx
I (xxx) ble_demo: advertising as wzp-ble-sensor
I (xxx) ble_demo: connected, handle=0
I (xxx) ble_demo: telemetry subscription: notify=1 indicate=0 enabled=1
I (xxx) ble_demo: MTU updated: channel=0 value=247
W (xxx) ble_demo: disconnected, reason=8
I (xxx) ble_demo: advertising as wzp-ble-sensor
```

实际句柄、MTU、地址和日志时间会不同。若 MTU 仍是 23，不代表 Notify 失败；4 字节 payload 在默认 ATT MTU 下也能传。

## 排错

| 现象 | 先查什么 |
|---|---|
| 扫不到设备 | 串口是否出现 `advertising`；手机定位/蓝牙是否开启；广播字段是否设置成功 |
| 连上后立刻断开 | 看 `disconnect reason`；查连接参数、手机兼容性、电源与天线 |
| 写命令没反应 | UUID 是否选对；是否只写了 1 字节；nRF Connect 是否显示 Write 成功 |
| 收不到 Notify | Telemetry 的 CCCD 是否打开；串口是否打印 `enabled=1`；任务是否在运行 |
| 断开后扫不到 | `BLE_GAP_EVENT_DISCONNECT` 中是否重新调用 `advertise()` |
| 要配对但失败 | 本实验是 Just Works，没有 MITM；产品需要 Passkey/Numeric Comparison 时见 4.9 |

## 证据回填

烧录后把以下内容补进本目录或笔记：

- `idf.py flash monitor` 的完整启动日志；
- nRF Connect 的扫描、GATT 表、CCCD 和 Notify 截图；
- 一次主动断开/重连的串口日志；
- 若做安全实验，再补配对与 `BLE_GAP_EVENT_ENC_CHANGE` 日志。
