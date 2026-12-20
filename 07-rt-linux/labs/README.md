# 07-rt-linux · 实验（labs）

> 实验平台：**树莓派 5（aarch64，Debian/trixie）**；Bootlin 原课程用 STM32MP157-DK，
> 本仓改用已有的 Pi 5。实验与笔记章节对应，**全部未做 ⬜**，实测数据落地后回填到对应章节。

## 实验列表

| # | 名称 | 对应章 | 内容 | 状态 |
|---|---|---|---|---|
| 01 | build-rt-kernel | ch02 | 编译主线内核（v6.12+）+ `CONFIG_PREEMPT_RT=y`；替换 Pi 5 内核；`uname -v` 与 `irq/*` 线程验证 | ⬜ |
| 02 | cyclictest-bench | ch04/ch05 | 普通内核 vs RT 内核、隔离前后，各跑空载 + stress-ng 压力双场景；记录 Max 对比表 | ⬜ |
| 03 | debug-latency | ch07 | 故意埋 bug 的 demo（未 mlockall + 无 PI mutex），按 7.2 动线用 timerlat/ftrace 定位修掉；产出可复跑的验收脚本（7.3 清单 12 条） | ⬜ |

## 预期交付

每个实验落地后：

1. 本目录建 `NN-名字/` 子目录，放脚本与原始输出（`cyclictest -h` 直方图、timerlat trace 摘要）。
2. 对应章节的「需 Linux 真机」标注处回填**真实数字**（Max/归因/配置）。
3. 书级 README 状态行从「实验未做」改为已落地清单。

## 参考

- Bootlin 官方 labs：<https://bootlin.com/doc/training/preempt-rt/>（lab 手册免费公开）
- rt-tests（cyclictest）：`apt install rt-tests`
- stress-ng / hackbench：`apt install stress-ng hackbench`
