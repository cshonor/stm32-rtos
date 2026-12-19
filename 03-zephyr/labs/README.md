# 03-zephyr/labs —— Zephyr 实验区（第二遍）

定位：**第二遍走的工程化路线**。01-stm32/labs/（裸机寄存器）和 02-freertos/labs/（调度原理）
全部真机跑通后才进这里——Zephyr 抽象层厚，没有裸机底子会被包死在框架里。

> 配套教材：《Zephyr RTOS Embedded C Programming》（Andrew Eliasz, Apress 2024）——
> Zephyr 唯一成体系的专门书，笔记平铺在书目录（[03-zephyr/README](../README.md)，
> ✅ 12 章 43 篇已写满，先行讲解——书的 API 有年代差，以官方文档为准绳）。

## 为什么值得走第二遍

- Zephyr ≈ MCU 上的「小 Linux」：devicetree / Kconfig / west / menuconfig，
  与 LDD-/09 的 Linux 设备树同一套语法，概念零迁移成本
- 统一驱动模型：换板基本不改应用代码（FreeRTOS 做不到）
- Apache 2.0，Linux 基金会托管，工业界采用面广（Nordic / NXP 等）

## 前置

- 01-stm32/labs/01–06 + 02-freertos/labs/01–04 真机全通
- 板：NUCLEO-F103RB（官方 target `nucleo_f103rb`）或 Blue Pill（`stm32_min_dev_blue`）
- 无板也能起步：`qemu_cortex_m3` target 可在 QEMU 里跑通前两个实验

## 环境（macOS 27.0.1 / arm64 实测，2026-12-15）

> 旧记录写于 Windows 时期，命令已过时；下面这套在本机**全流程实跑通过**：
> west **1.5.0** · Zephyr main `9c14df822162` · Zephyr SDK **1.0.1**（`arm-zephyr-eabi-gcc 14.3.0`）·
> Python **3.12.14** venv · CMake 4.4.3 · dtc 1.7.2 / ninja 1.13.2（micromamba conda-forge）。
> 四层依赖不只是「装个包」，正是 [3.1 west 是什么](../03-dev-environment-build/3.1~3.4-west-一个Zephyr应用的最小骨架-Kconfig怎么工作-构建产物解剖.md#31-westmanifestinitupdatebuildflashdebug-一条链)
> 讲的「Zephyr 不是一个仓库」：west 只是 workspace 管理器，源码、modules、SDK 各在一处。

```bash
# ① host tools：绕开系统目录，用 micromamba conda-forge（实测 507 kB）
micromamba install -n cdev -c conda-forge ninja dtc gperf
# ② Python 3.12 venv + west（官方 strongly recommended 3.12，别用 3.13）
~/.local/bin/python3.12 -m venv ~/zephyrproject/.venv
source ~/zephyrproject/.venv/bin/activate && pip install west
# ③ 多仓库 workspace（69 个项目 / 8.5 G）
#    west init 内部全量 clone 在本机被 reset；改浅克隆 + west init -l 绕开
git -c http.version=HTTP/1.1 clone --depth 1 https://github.com/zephyrproject-rtos/zephyr.git ~/zephyrproject/zephyr
cd ~/zephyrproject && west init -l zephyr && west update
west packages pip --install   # 新流程，取代旧的 pip install -r scripts/requirements.txt
west zephyr-export            # 注册 CMake package，让 find_package(Zephyr) 找得到
# ④ 独立 SDK（minimal + 只装 arm 工具链）
cd ~/zephyrproject/zephyr && west sdk install -b ~ -t arm-zephyr-eabi
```

> 本机网络两处实测坑：macOS 系统代理指向 `127.0.0.1:7897` 但客户端未开，
> Python `urllib`/`requests` 读系统代理会 `Connection refused` / 超时 → 全程 `NO_PROXY='*'`；
> GitHub release 大文件直连超时，走镜像下载后**必须**用官方 `sha256.sum` 校验。
> SDK `setup.sh` 在 macOS 上打印 `SKIPPED: macOS host tools are not available yet`，
> 但 `hosttools/opt/qemu/bin/qemu-system-arm` 实际可用（01-hello 的 QEMU 验收就是它跑的）。

构建模板（第一条已在 `qemu_cortex_m3` 实测，真板与 menuconfig 未实测）：

```bash
west build -p always -b qemu_cortex_m3 03-zephyr/samples/hello_world
west build -p always -b nucleo_f103rb 03-zephyr/samples/hello_world
west flash        # 板载 ST-LINK 直接烧
west build -t menuconfig   # 配置界面，和 Linux 内核 menuconfig 同款交互
```

## 实验规划（与 02-freertos/ 一一对照，学两遍 = 记两遍）

- 01-hello：hello world + shell（对照 02-freertos/01 两任务点灯，先熟悉 west 工作流）
- 02-threads-msgq：双线程 + k_msgq（对照 02-queue，中断→队列→任务）
- 03-semaphore：k_sem 做按键去抖（对照 03-semaphore）
- 04-mutex-priority：k_mutex + 优先级反转（对照 04-mutex-priority，CONFIG_ 开配置看差异）

## API 对照速查

| 02-freertos/ 里学的 | Zephyr 对应 |
|---|---|
| xTaskCreate | k_thread_create |
| xQueueSend / xQueueReceive | k_msgq_put / k_msgq_get |
| xSemaphoreCreateBinary / take·give | k_sem_take / k_sem_give |
| xSemaphoreCreateMutex | k_mutex_lock / k_mutex_unlock |
| vTaskDelay | k_sleep / k_msleep |
| FreeRTOSConfig.h | Kconfig（CONFIG_*） |

## 纪律（沿用全仓惯例）

- 每个实验真机（或 QEMU）跑通再写笔记，实测输出贴进 lab README
- 重点记「FreeRTOS 里怎么做 / Zephyr 里怎么做 / 框架替我包了什么」
- 64KB Flash 是硬约束：功能加不进去时看 .map 文件，分析谁的锅
