# Cross-ref · Harris ↔ CSAPP Ch4

> 两本书分工不同：Harris 讲数字硬件和处理器结构，CSAPP 用 Y86/PIPE 讲程序如何被处理器执行。

| Harris | 本仓笔记 | CSAPP 对照 |
|---|---|---|
| §2.8–2.9 | [组合模块](../ch02_combinational/2.8_组合逻辑模块.md) · [时序](../ch02_combinational/2.9_时序.md) | [Ch4 §4.2](https://github.com/cshonor/hft-embedded-linux-study/tree/main/02-computer-systems/chapter-04-processor-architecture) |
| §3.2 / 3.5 | [触发器](../ch03_sequential/3.2_锁存器和触发器.md) · [时序约束](../ch03_sequential/3.5_时序逻辑电路的时序.md) | 寄存器、时钟、冒险 |
| §5.2 / 5.5 | [算术电路](../ch05_digital_blocks/5.2_算术电路.md) · [存储器](../ch05_digital_blocks/5.5_存储器阵列.md) | ALU、寄存器堆、存储器 |
| §6.x ARM + 6.8 x86 | [体系结构](../ch06_architecture/README.md) | [机器级程序](https://github.com/cshonor/hft-embedded-linux-study/tree/main/02-computer-systems/chapter-03-machine-level-programs) |
| §7.3 / 7.5 | [单周期](../ch07_microarchitecture/7.3_单周期处理器.md) · [流水线](../ch07_microarchitecture/7.5_流水线处理器.md) | SEQ、PIPE、转发、停顿、冲刷 |
| §7.7 | [高级微结构](../ch07_microarchitecture/7.7_高级微结构.md) | 超标量、乱序、分支预测 |
| §8.3 / 8.4 | [Cache](../ch08_memory/8.3_高速缓存.md) · [VM](../ch08_memory/8.4_虚拟存储器.md) | CSAPP Ch6 / Ch9 |
| 在线 Ch9 | [I/O 系统](../ch09_io_online/9.0_I-O系统与RPi实践.md) | 系统 I/O、设备、中断 |

## 怎么一起读

1. Harris 先建立“电路由寄存器、ALU、控制逻辑组成”的硬件图景。
2. CSAPP 再用 Y86 把取指、译码、执行、访存、写回串成时间线。
3. 最后回到 ARM：把抽象模型映射到真实 ISA、异常、总线和存储系统。

## 本路线分工

- **CSAPP 为主**：程序执行、流水线、Cache、VM。
- **Harris 为主**：门级、触发器、时序、Verilog、微结构数据通路。
- 两者都不是为了背术语，而是为了能从 C 代码一直追到硬件行为。
