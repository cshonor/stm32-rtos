# 00.5 · 数字逻辑与 CPU（Digital Logic / CPU）

> **freestanding 路径 · 硬件地基第二站**（承 [电路](../00-circuit-analysis/README.md)、
> 启 [模电](../00.7-analog-electronics/README.md)）：在写第一行裸机 C 之前，先钉住“位/门/触发器/
> 存储器/流水线”这套硬件词汇——它们解释了后面为什么寄存器是 32 位、为什么中断要同步、
> 为什么 `volatile` 和内存屏障不是玄学。全路径主线见[仓库顶层 README](../README.md#这是一条-freestanding-学习路径)。
>
> **来源**：2026-12 从 `hft-embedded-linux-study/00-digital-logic-cpu` 整目录迁入。
> **结构**：一章一个文件夹 · 一小节一个 md；实验与练习记录放 `lab_logisim/`。
> **公式记号（纯文本，无需 MathJax）**：`X'` = 逻辑非；`Σm(...)` = 最小项之和（SOP），
> `ΠM(...)` = 最大项之积（POS）；`·` = 布尔与，`+` = 布尔或；下标写成 `V_DS`。

## 先看结论：这本书在 freestanding 路线里怎么用

不要把它学成“背完整本 Harris”。我们借它建立三层能力：

1. **器件层**：MOS 怎么变成门，门怎么变成触发器、存储器、ALU。
2. **实现层**：CPU 怎么取指、译码、执行，流水线为什么会有冒险。
3. **软件后果**：32 位寄存器、对齐访问、Cache、中断同步、`volatile`、屏障分别从哪里来。

因此本路线 **ch04 Verilog 要学**：不是为了马上去做 FPGA，而是因为 Verilog 是“把电路写清楚”的最直接语言。
如果时间紧，可以只精读 4.1–4.6 和 4.9，4.7/4.8 按项目需要补；但不能把整章跳过。

## 文件夹地图

```text
00.5-digital-logic/
├── ch01_binary/              # 二进制、逻辑电平、CMOS、功耗
├── ch02_combinational/       # 组合逻辑、MUX、译码器、冒险
├── ch03_sequential/          # 锁存器、触发器、FSM、时序约束
├── ch04_hdl/                 # Verilog：结构/行为/时序/FSM/Testbench
├── ch05_digital_blocks/      # ALU、寄存器堆、存储器阵列、逻辑阵列
├── ch06_architecture/        # 指令集、汇编、ARM 与 x86
├── ch07_microarchitecture/   # 单周期、多周期、流水线
├── ch08_memory/              # Cache、虚拟存储器、AMAT
├── ch09_io_online/           # I/O、MMIO、中断与 Raspberry Pi 实践
├── cross_ref/                # CSAPP / STM32 / HFT 对照
├── lab_logisim/              # 手搭电路与实验记录
└── summary/                  # 速记
```

进入某一章先看该目录下的 `README.md`（小节索引表）。

| 章文件夹 | 书名 |
|---|---|
| [ch01_binary](./ch01_binary/README.md) | 第1章 二进制 |
| [ch02_combinational](./ch02_combinational/README.md) | 第2章 组合逻辑设计 |
| [ch03_sequential](./ch03_sequential/README.md) | 第3章 时序逻辑设计 |
| [ch04_hdl](./ch04_hdl/README.md) | 第4章 HDL / Verilog |
| [ch05_digital_blocks](./ch05_digital_blocks/README.md) | 第5章 数字构建模块 |
| [ch06_architecture](./ch06_architecture/README.md) | 第6章 体系结构 |
| [ch07_microarchitecture](./ch07_microarchitecture/README.md) | 第7章 微结构 |
| [ch08_memory](./ch08_memory/README.md) | 第8章 存储器系统 |
| [ch09_io_online](./ch09_io_online/README.md) | 在线第9章 I/O |

## 档位

- **精读**：后续代码会直接用到，或能解释一个常见硬件现象。
- **浅读**：建立正确直觉，不追求手算每个门延迟。
- **可选\***：FPGA、HFT 或具体项目需要时再深挖。

## 推荐顺序

1. `ch01`：1.3 数字抽象 → 1.5 逻辑门 → 1.6 噪声容限 → 1.7 CMOS → 1.8 功耗。
2. `ch02`：2.2/2.3 布尔代数 → 2.8 MUX/译码器/加法器 → 2.9 延迟与冒险。
3. `ch03`：3.2 触发器 → 3.3 同步逻辑 → 3.4 FSM → 3.5 建立/保持时间。
4. `ch04`：4.1–4.6 必读，4.9 Testbench 必读；4.7/4.8 选读。
5. `ch05–ch08`：ALU/寄存器 → ARM 指令 → 流水线 → Cache/VM。
6. `ch09`：把前面的位、寄存器、时序、中断收束到 MMIO 和驱动。

## 学习深度（门级止于哪）

- **裸机/驱动路线**：CMOS→NAND/NOR 门级必吃透；MUX、译码器、D-FF 当黑盒也能用，但要能画出输入输出关系。
- **Linux 驱动/系统**：重点抓 setup/hold/skew、寄存器/FIFO/计数器职责、FSM 思想、MMIO 与中断同步。
- **CSAPP vs Harris**：处理器执行/流水线/Cache/VM 以 CSAPP 为主；Harris 提供门级、时序和 Verilog 的硬件底座。

## 联动

- [CSAPP Ch4](https://github.com/cshonor/hft-embedded-linux-study/tree/main/02-computer-systems/chapter-04-processor-architecture)
- [ARM 体系结构](https://github.com/cshonor/hft-embedded-linux-study/tree/main/07-arm-architecture)
- [Raspberry Pi 实践](https://github.com/cshonor/hft-embedded-linux-study/tree/main/projects/P5-raspberry-pi-embedded)

## 小节笔记模板

```markdown
# X.Y 标题

> **Core Concept:** 一句话结论
> **Link Target:** 前后章节 / 板级落点
> **档位:** 精读 | 浅读 | 可选*

## 这一节要解决什么
## 先用人话说一遍
## 首见术语表
## 机制与代码
## 坑点速查
## 板级 / C 语言关联
## 代码自测
## 衔接
```

## 一句话

**一章一夹、一小节一文件；Verilog 不是装饰，而是把“时序电路到底由什么构成”写出来。**
