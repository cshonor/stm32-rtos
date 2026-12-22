# 08-bootloader：Bootloader → App 跳转（双镜像）

> 状态：✅ **真机已验收**（2026-12-22，NUCLEO-F103RB，ST-Link/V2-1 + xPack openocd 0.12.0，
> Windows 11 + winget LLVM 22.1.8 / GnuWin32 make 3.81）。验收证据见下文「烧录与验收」。
> 对应笔记：[hardware §6.15](../../../hardware/README.md)（Bootloader 三件事）、
> [11.6 高级用法](../../11-linker/11.4~11.6-重定位-映射文件-高级用法.md#116-高级用法)（跳转三件事 / 配置区 magic）、
> 顶层 README「面试备战」题④（OTA：Bootloader + 双分区 + CRC + **标志位最后写**）。

## 目标

用最小的两个镜像回答一个问题：**“Bootloader 把 CPU 交给 App”这件事到底改了哪些硬件状态**。

```
bootloader/   烧 0x08000000（占前 16K）：初始化 → 慢闪×3 → 写 bl_magic → 设 VTOR/MSP → 跳
app/          烧 0x08004000（占后 112K）：被跳过去之后跑，快闪 + 读回 bl_magic 自证身份
```

## 构建（主机侧，已验证）

```bash
make -C bootloader     # bl.elf：向量表 @0x08000000，bl.bin = 540 B
make -C app            # app.elf：向量表 @0x08004000，app.bin = 604 B
```

链接级核验（骨架已做，真机验收照抄即可）：

| 核验项 | 命令 | 期望值 |
|---|---|---|
| App 向量表位置 | `llvm-nm app/app.elf \| grep g_vectors` | `08004000` |
| App 向量表第 0 字（栈顶） | `llvm-objdump -s -j .isr_vector app/app.elf` | `00500020`（0x20005000） |
| App 向量表第 1 字（入口） | 同上 | `61400008`（0x08004061，Reset_Handler+Thumb 位） |
| 魔数地址（两边应一致） | `make -C app symbols \| grep magic` | 0x20000000 / 0x20000004 |

## 烧录与验收（✅ 2026-12-22 真机实测通过）

```bash
make -C app BOARD_FLASH_ORIGIN=0x08004000 flash     # ① 先烧 App（0x08004000）
make -C bootloader flash                            # ② 再烧 BL（0x08000000）
```

顺序不能反：先烧 BL 而 App 区是空 Flash（0xFF），上电读向量表拿到 0xFFFFFFFF 的 MSP/PC，直接 HardFault。

实测结果（两次烧录均 `** Verified OK **`；复位运行 8s 后 halt 读回）：

```
=== SRAM .noinit ===
0x20000000: b1b1b1b1 a0a0a0a0 24004603 5d11e00d
              ↑ bl_magic     ↑ app_magic  ↑ app boot_stage=03（strb 只写低字节）
=== VTOR ===
0xe000ed08: 08004000          ← 跳转三件事之②生效（上电默认 0）
pc  = 0x08004156              ← App .text 区（快闪循环里的 delay_ms）
msp = 0x20004ff8              ← App 向量表第 0 字 0x20005000 减去几层栈帧
```

验收证据（对应 lab 惯例：不靠“灯亮了”主观判断）：

1. **串口**：先 `[BL] alive @0x08000000` → 3 次慢闪 → `[BL] jump -> 0x08004000` → `[APP] alive @0x08004000`、`bl_magic=0xb1b1b1b1`（非 0xB1B1B1B1 就不是从 BL 跳的）
   - ⚠ 本实验 uart.c 用的是 **USART1（TX=PA9）**，而 NUCLEO-F103RB 板载 ST-Link 虚拟串口（COM3）接的是 **USART2（PA2/PA3）**——不飞线的话 COM3 上看不到这些打印。本次验收以 SWD 读回（证据 3/4）为准；要串口证据需把 PA9 接到 USB 转串口，或把 uart.c 改到 USART2。
2. **灯节奏变化**：慢闪（BL）→ 快闪（App）——肉眼辅助。✅ 实测可见；按板子复位键可重放。
3. **SWD 读回**（替代 `make probe` 的等效命令）：读回 0x20000000 处 `bl_magic = 0xB1B1B1B1`、0x20000004 处 `app_magic = 0xA0A0A0A0`、0x20000008 低字节 `boot_stage = 03`（两个镜像的 Reset_Handler 都跑到 stage 3）✅
4. **VTOR / pc / msp**：`mdw 0xE000ED08` = 0x08004000，pc 落在 App .text（0x08004156），msp = 0x20004ff8（App `_estack` 0x20005000 减栈帧）✅——证明跳转三件事（关中断 / VTOR / MSP）全部生效
5. **gdb**（`tools/dbg.sh app/app.elf`）：`break main` 命中时 `reg msp` 应等于 App 链接的 `_estack`（0x20005000），且 `x/2xw 0x08004000` 与上表一致（本次用证据 4 的 openocd 直读覆盖同一观测点）

## 坑点（真机验收后补充）

- **delay_ms 比名义慢约 2.5 倍，复位后 3 秒就 halt 会误判"BL 卡死"**（实测踩过）：
  -Os 下内层循环是 6 条指令且 ldr/str 互相依赖（见 `bl.elf` 反汇编 0x08000164 处），
  一轮约 10 个周期 → `delay_ms(300)` 实测约 750ms，BL 三次慢闪全程约 4.5s。
  第一次探针 `sleep 3000` 后 halt 抓到 `pc=0x08000164`（delay_ms 内层）、
  `VTOR=0`、app_magic 是上一次 boot 的残留（低字节被本次 BL 的 strb boot_stage=3 改成 a0a0a003）——
  看着像"跳转失败"，其实只是 BL 还在慢闪。`sleep 8000` 后一切正常。
  教训：`.noinit` 读回要和"时序"一起看，断电不丢的 SRAM 残留既能自证也能误导。
- **boot_stage 是 strb 字节写**：0x20000008 读出来是 `24004603`，只有低字节 03 是
  本 boot 写的 stage 3，高 3 字节是 SRAM 残留——别按整个 word 判等。
- **漏设 VTOR**：跳转后程序能跑、但中断全进 BL 的向量表（CM3 上电默认 VTOR=0）。
  本骨架的三件事（关中断 → VTOR → MSP）缺一不可，见 `bootloader/main.c: jump_to_app()`。
- **App 链接脚本 ORIGIN 必须与 BL 大小错开**：BL 上限在 `bootloader/linker.ld`
  的 `LENGTH = 16K` + `ASSERT` 卡死；BL 写超 16K 链接直接失败，不会静默踩 App。
- **烧 App 必须带 `BOARD_FLASH_ORIGIN=0x08004000`**：openocd 烧 `.bin` 是纯字节流，
  地址是人给的；给错就把 App 烧到 0x08000000 覆盖 BL。
- **两个镜像各自链接，同名 `.noinit` 变量地址可能不同**——验收读魔数以
  `make symbols` 输出的地址为准，别硬编码。
- **升级判定的雏形**：真 OTA 里 `bl_magic` 的位置放的是“备用区镜像 CRC 已通过 +
  请求升级标志”，而且**标志必须最后写**（题④：任何时刻断电都能回旧镜像）。
  本骨架只演示跳转，升级判定留作后续实验。
