# Cross-ref · Harris ↔ CSAPP Ch4

> 两本书分工不同：Harris 讲数字硬件和处理器结构，CSAPP 用 Y86/PIPE 讲程序如何被处理器执行。

| Harris | 本仓笔记 | CSAPP 对照 |
|---|---|---|
| §2.8–2.9 | [组合模块](../ch02_combinational/2.7~2.8.1-卡诺图-组合逻辑模块-编码器Encoder.md#28-组合逻辑模块) · [时序](../ch02_combinational/2.8.5~2.10-加法器-时序-总结.md#29-时序) | [Ch4 §4.2](https://github.com/cshonor/hft-embedded-linux-study/tree/main/02-computer-systems/chapter-04-processor-architecture) |
| §3.2 / 3.5 | [触发器](../ch03_sequential/3.1~3.3-引言-锁存器和触发器-同步逻辑设计.md#32-锁存器和触发器) · [时序约束](../ch03_sequential/3.4~3.7-有限状态机-时序逻辑电路的时序-并行-总结.md#35-时序逻辑电路的时序) | 寄存器、时钟、冒险 |
| §5.2 / 5.5 | [算术电路](../ch05_digital_blocks/5.1~5.3-引言-算术电路-数制系统.md#52-算术电路) · [存储器](../ch05_digital_blocks/5.4~5.7-时序电路模块-存储器阵列-逻辑阵列-总结.md#55-存储器阵列) | ALU、寄存器堆、存储器 |
| §6.x ARM + 6.8 x86 | [体系结构](../ch06_architecture/README.md) | [机器级程序](https://github.com/cshonor/hft-embedded-linux-study/tree/main/02-computer-systems/chapter-03-machine-level-programs) |
| §7.3 / 7.5 | [单周期](../ch07_microarchitecture/7.1~7.3-引言-性能分析-单周期处理器.md#73-单周期处理器) · [流水线](../ch07_microarchitecture/7.4~7.6-多周期处理器-流水线处理器-硬件描述语言表示.md#75-流水线处理器) | SEQ、PIPE、转发、停顿、冲刷 |
| §7.7 | [高级微结构](../ch07_microarchitecture/7.7~7.9-高级微结构-现实世界视角-总结.md#77-高级微结构) | 超标量、乱序、分支预测 |
| §8.3 / 8.4 | [Cache](../ch08_memory/8.1~8.5-引言-存储器系统性能分析-高速缓存-虚拟存储器-总结.md#83-高速缓存) · [VM](../ch08_memory/8.1~8.5-引言-存储器系统性能分析-高速缓存-虚拟存储器-总结.md#84-虚拟存储器) | CSAPP Ch6 / Ch9 |
| 在线 Ch9 | [I/O 系统](../ch09_io_online/9.0_I-O系统与RPi实践.md) | 系统 I/O、设备、中断 |

## 怎么一起读

1. Harris 先建立“电路由寄存器、ALU、控制逻辑组成”的硬件图景。
2. CSAPP 再用 Y86 把取指、译码、执行、访存、写回串成时间线。
3. 最后回到 ARM：把抽象模型映射到真实 ISA、异常、总线和存储系统。

## 本路线分工

- **CSAPP 为主**：程序执行、流水线、Cache、VM。
- **Harris 为主**：门级、触发器、时序、Verilog、微结构数据通路。
- 两者都不是为了背术语，而是为了能从 C 代码一直追到硬件行为。
