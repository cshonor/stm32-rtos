# ch04 · 基准、压测与分析工具 —— 章节导航

> Bootlin 课程 Day 1 Afternoon · Lecture + Lab「Tools: Benchmarking, Stressing and Analyzing」。
> 方法论一句话：**先测，再调，调完复测**——ch05/ch06 的所有动作都要回到本章验证。
> 对应实验：[`labs/02-cyclictest-bench`](../labs/README.md)（⬜ 未做）

## 本章讲什么

**实时工程的工具链五件套：cyclictest 量延迟、stress-ng/hackbench 施压、ftrace 看现场、
timerlat 自动归因、LTTng/kernelshark 过夜录像。** 每个工具回答一个具体问题，组合成排障流水线（ch07 用）。

## 只看这一页（速览）

**主线一句话**：cyclictest 的 Max 是交付指标，其余工具负责解释 Max 为什么大。

| 小节 | 一句话结论 |
|---|---|
| 4.1 cyclictest | 行业事实标准：周期线程「该醒 vs 实际醒」的差；**只看 Max 列** |
| 4.2 stress-ng / hackbench | 制造 CPU/内存/IO/调度压力——空载数字没有说服力 |
| 4.3 ftrace | `wakeup_rt` tracer 记录最差一次「唤醒→运行」的完整事件链 |
| 4.4 osnoise / timerlat | v5.14+ 内核态自动归因：IRQ / 线程 / 硬件三层 |
| 4.5 LTTng / kernelshark | 过夜低开销采集 + 可视化，毛刺事后倒带 |

**本章最容易踩的坑**

- 看 avg 不看 Max——avg 用来观察趋势，验收只认 Max（4.1）
- 跑 10 秒就收工——尾延迟是稀有事件，百万次起步 + 上压力（4.1/4.2）
- 压力无脑拉满——要模拟真实负载谱，拉满只测出永远达不到的场景（4.2）
- 验收测量时开着 ftrace——tracer 有开销，测与查要分开跑（4.3）
- 以为 timerlat 替代 cyclictest——归因用 timerlat，用户态真实路径验收仍用 cyclictest（4.4）

## 工具速查卡

| 工具 | 一句话作用 | 易错点 |
|---|---|---|
| `cyclictest -t N -p 80 -i 1000 -a <cpu> -n -l 1000000 -h 400` | 量调度延迟，输出 Min/Act/Avg/**Max** | 只认 Max；至少百万次 |
| `stress-ng --cpu 4 --io 2 --vm 2 --timeout 60s` | 混合压力 | 模拟真实负载谱，别无脑拉满 |
| `hackbench -s 512 -l 2000 -g 8` | 调度器/IPC 压力发生器 | 分数无意义，只当压力源 |
| ftrace `wakeup_rt` | 记录最差一次唤醒延迟的事件链 | 别在验收测量时开着 |
| `timerlat` tracer | 内核态延迟 + 自动归因 | 需内核 ≥ 5.14 |
| `hwlatdetect` | 抓固件黑洞（OS 不可见的时钟跳变） | 报大值先查 BIOS/固件（3.1） |
| `lttng` + `kernelshark` | 过夜低开销录像 + 可视化 | 先定「找什么」再开录 |

## 小节清单

| 小节 | 标题 | 笔记 |
|---|---|---|
| 4.1 | cyclictest：量延迟的事实标准 | [4.1](4.1~4.3-cyclictest读法-stressng与hackbench施压-ftrace调度追踪.md#41-cyclictest量延迟的事实标准) |
| 4.2 | stress-ng 与 hackbench：施压 | [4.2](4.1~4.3-cyclictest读法-stressng与hackbench施压-ftrace调度追踪.md#42-stress-ng-与-hackbench施压) |
| 4.3 | ftrace 与调度追踪 | [4.3](4.1~4.3-cyclictest读法-stressng与hackbench施压-ftrace调度追踪.md#43-ftrace-与调度追踪) |
| 4.4 | osnoise 与 timerlat：自动归因 | [4.4](4.4~4.5-osnoise与timerlat自动归因-lttng与离线分析.md#44-osnoise-与-timerlat自动归因) |
| 4.5 | LTTng 与离线分析 | [4.5](4.4~4.5-osnoise与timerlat自动归因-lttng与离线分析.md#45-lttng-与离线分析) |

## 读完本章你应该能回答

- cyclictest 输出里哪一列进验收报告？为什么？
- 空载 Max 30μs、内存压力下 Max 400μs，下一步怀疑什么？
- timerlat 归因到 thread（kworker/R-rcu_g），该改什么？（提示：5.4）
- ftrace 和 LTTng 的分工是什么？

## 前置 / 后续

- **前置**：[ch02](../02-preempt-rt/README.md)（IRQ 线程是归因高频词）、[ch03](../03-rt-hardware/README.md)（硬件归因）
- **后续**：[ch05 调优](../05-rt-tuning/README.md)（工具验证的对象）
  → 实验 [`labs/02-cyclictest-bench`](../labs/README.md)（⬜）

## 本章技术债（诚实记录）

| 债 | 为什么现在不还 |
|---|---|
| 树莓派 5 空载/压力 cyclictest 真实数字 | 实验 02 未做，落地后回填对比表 |
| LTTng 只给了骨架命令 | 用得少；ch07 实验需要时按官方文档展开 |
