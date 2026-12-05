# 00.5 · 数字逻辑与 CPU（Digital Logic / CPU）

> **freestanding 路径 · 硬件地基第二站**（承 [电路](../00-circuit-analysis/README.md)、
> 启 [模电](../00.7-analog-electronics/README.md)）：在写第一行裸机 C 之前，先钉住"位/门/触发器/
> 存储器/流水线"这套硬件词汇——它们解释了后面为什么寄存器是 32 位、为什么中断要同步、
> 为什么 `volatile` 和内存屏障不是玄学。全路径主线见[仓库顶层 README](../README.md#这是一条-freestanding-学习路径)。
> **来源**：2026-12 从 `hft-embedded-linux-study/00-digital-logic-cpu` 整目录迁入（102 篇 md），
> 跨仓引用已改写为 HFT GitHub 绝对链接，点击仍可回溯原笔记。
> **结构：** 一章一个文件夹 · 一小节一个 md  
> **公式记号（纯文本，无需 MathJax）**：`X'` = 逻辑非（X 上方加一横，如 `(A+B)'`）；
> `Σm(...)` = 最小项之和（SOP），`ΠM(...)` = 最大项之积（POS）；`·` = 布尔与，`+` = 布尔或；
> 下标写成 `V_DS`（下划线后即下标）。原书公式已全部转成这套写法。  
> **联动（原 HFT 模块，链接指向原仓）**：[CSAPP Ch4](https://github.com/cshonor/hft-embedded-linux-study/tree/main/02-computer-systems/chapter-04-processor-architecture) · [07 ARM](https://github.com/cshonor/hft-embedded-linux-study/tree/main/07-arm-architecture) · [P5 实战](https://github.com/cshonor/hft-embedded-linux-study/tree/main/projects/P5-raspberry-pi-embedded)

## 文件夹地图

```
00-digital-logic-cpu/
├── ch01_binary/              # 第1章 … 每小节一个 md
├── ch02_combinational/       # 第2章  ★2.8 MUX  2.9 时序
├── ch03_sequential/          # 第3章  ★3.2 触发器  3.5 时序约束
├── ch04_hdl/                 # 第4章 Verilog（嵌入式读 IP / HFT FPGA 必学）
├── ch05_digital_blocks/      # 第5章  ★5.2 ALU  5.5 存储器阵列
├── ch06_architecture/        # 第6章  ★ARM ISA  + 6.8 x86
├── ch07_microarchitecture/   # 第7章  ★7.3 单周期  7.5 流水线冲突
├── ch08_memory/              # 第8章  ★8.3 Cache  8.4 VM
├── ch09_io_online/           # 在线第9章 I/O / RPi
├── cross_ref/                # ↔ CSAPP / STM32 / HFT
├── lab_logisim/
└── summary/
```

进入某一章先看该目录下的 `README.md`（小节索引表）。

| 章文件夹 | 书名 |
|----------|------|
| [ch01_binary](./ch01_binary/README.md) | 第1章 二进制 |
| [ch02_combinational](./ch02_combinational/README.md) | 第2章 组合逻辑设计 |
| [ch03_sequential](./ch03_sequential/README.md) | 第3章 时序逻辑设计 |
| [ch04_hdl](./ch04_hdl/README.md) | 第4章 HDL / Verilog（FPGA·读厂商 IP） |
| [ch05_digital_blocks](./ch05_digital_blocks/README.md) | 第5章 数字构建模块 |
| [ch06_architecture](./ch06_architecture/README.md) | 第6章 体系结构 |
| [ch07_microarchitecture](./ch07_microarchitecture/README.md) | 第7章 微结构 |
| [ch08_memory](./ch08_memory/README.md) | 第8章 存储器系统 |
| [ch09_io_online](./ch09_io_online/README.md) | 在线第9章 I/O |

## 档位（写在每个小节文件头）

- **精读** — 必抠（MUX / FF / **Verilog** / ALU / ARM / 流水线冲突 / Cache）  
- **浅读** — 扫过建立直觉  
- **可选\*** — 书中带星拓展（如 4.7–4.8）  

## 学习深度（门级止于哪）

HFT / CSAPP / 底层路线：**CMOS→NAND/NOR 门级必吃透；3–8/MUX 门级强烈建议；版图与工艺公式浅尝。**  
→ [学习深度_门级到译码.md](./学习深度_门级到译码.md)

**Linux 驱动 / 系统（不上裸机门电路）· 时序章抓手：**  
setup/hold/skew · 寄存器/FIFO/计数器职责 · FSM 思想；锁存/FF 内部可跳。  
→ [学习深度_时序对Linux驱动.md](./学习深度_时序对Linux驱动.md)

**同路线 · 组合章抓手：**  
黑盒行为（位掩码 / 译码·复用）· **延迟与毛刺**；不选手绘门级。  
→ [学习深度_组合对Linux驱动.md](./学习深度_组合对Linux驱动.md)

**CSAPP vs Harris（谁当主粮）：**  
处理器执行/流水线/Cache/VM → **CSAPP**；Harris 门级/Verilog 不主攻。  
→ [学习路线_CSAPP与Harris_Linux驱动.md](./学习路线_CSAPP与Harris_Linux驱动.md)

## 学习节奏

1. `ch02` **2.8 黑盒 + 2.9**（布尔/画门可归档）+ `ch03` **3.5 / 3.4 思想**（3.2 可归档）  
2. `ch04` 跳过（本路线）  
3. `ch05` 5.2/5.4/5.5（积木当黑盒）  
4. `ch06` ARM + 6.8 x86  
5. `ch07` 7.3/7.5 → `cross_ref/csapp_ch4_link.md`  
6. `ch08` Cache/VM → `cross_ref/hft_x86_timing.md`  
7. `ch09` 选做  

## 小节笔记模板（已预置）

```markdown
> **Core Concept:** …
> **Link Target:** …
> **档位:** 精读 | 浅读 | 可选*

## 状态
- [ ] 已读
- [ ] 已写要点

## 笔记
（子小节如 2.8.1 用本文件内 ## 标题展开）
```

## 一句话

**一章一夹、一小节一文件**；正文 1–8 + 在线 9；**Ch4 Verilog 必学**；对照 CSAPP 盯 **ch07 / 7.5 流水线冲突**。
