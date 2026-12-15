# 01-hello：hello world + shell

> 状态：✅ **QEMU 验证通过**（2026-12-15，macOS 27.0.1 / arm64，west 1.5.0 + Zephyr SDK 1.0.1）；
> 真板 `nucleo_f103rb` 待跑。app 在 [03-zephyr/samples/hello_world](../../samples/hello_world/)。
> 前置：01-stm32/ + 02-freertos/ 全通（见 [03-zephyr/README](../README.md)）

对照：02-freertos/labs/01-hello-task（先熟悉 west 工作流，再谈任务）

- 目标：`west build -b qemu_cortex_m3 03-zephyr/samples/hello_world` 跑通，QEMU 看到 hello 输出
- 步骤：west init/update → build → flash（真板）→ 改一行代码重烧
- 验收：串口输出 + `.elf` 大小 vs 02-freertos/01 对照（64K Flash 约束的第一笔账）

## 实测输出（QEMU，非上板）

环境：Zephyr main `9c14df822162`，`arm-zephyr-eabi-gcc (Zephyr SDK 1.0.1) 14.3.0`，
CMake 4.4.3 / ninja 1.13.2 / dtc 1.7.2，`prj.conf` 为空（hello world 不需要任何 Kconfig）。
构建目录用 `-d /tmp/zephyr-lab01-build` 放到仓外，不污染仓库。

```text
$ west build -p always -b qemu_cortex_m3 -d /tmp/zephyr-lab01-build 03-zephyr/samples/hello_world
...
[134/134] Linking C executable zephyr/zephyr.elf
Memory region         Used Size  Region Size  %age Used
           FLASH:       10384 B       256 KB      3.96%
             RAM:        4184 B        64 KB      6.38%
        IDT_LIST:           0 B        32 KB      0.00%
Generating files from /tmp/zephyr-lab01-build/zephyr/zephyr.elf for board: qemu_cortex_m3/ti_lm3s6965

$ qemu-system-arm -M lm3s6965evb -kernel /tmp/zephyr-lab01-build/zephyr/zephyr.elf -nographic -serial mon:stdio
*** Booting Zephyr OS build 9c14df822162 ***
Hello World from qemu_cortex_m3
```

`main.c` 只有一句 `printk("Hello World from %s\n", CONFIG_BOARD)`，串口不用自己初始化——
正是「工程化第二遍」和 02-freertos/01 手搭一切的第一个体感差异。

## 第一笔账：64K Flash 约束

| | FreeRTOS 骨架（02-freertos/01，仓内既有实测） | Zephyr hello_world（本次 QEMU 实测） |
|---|---|---|
| FLASH | 7.7 K（7720 B） | **10384 B ≈ 10.1 K** |
| RAM | — | 4184 B |

原预期「Zephyr 大一个数量级」**被实测推翻**：只大约 1.35 倍。
原因是 `prj.conf` 为空、没开 shell / 多线程 / 网络，Zephyr 只链接了用得到的那部分；
抽象层的账要等 02-threads-msgq 打开更多 `CONFIG_` 再看，别在这里下结论。

- 坑点：待记（真板 `west flash`、shell 与 `menuconfig` 均未实测）
