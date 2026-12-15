# 01-hello：hello world + shell

> 状态：⬜ 代码骨架已建（app 在 [03-zephyr/samples/hello_world](../../samples/hello_world/)，可 `west build`）；待装 west + SDK 后真机/QEMU 验证。前置：01-stm32/ + 02-freertos/ 全通（见 [03-zephyr/README](../README.md)）

对照：02-freertos/labs/01-hello-task（先熟悉 west 工作流，再谈任务）

- 目标：`west build -b nucleo_f103rb 03-zephyr/samples/hello_world` 跑通，
  板上（或 QEMU `qemu_cortex_m3`）看到 hello 输出
- 步骤：west init/update → build → flash → 改一行代码重烧
- 验收：板上串口输出 + `.bin` 大小 vs 02-freertos/01 对照（64K Flash 约束的第一笔账：
  FreeRTOS 骨架 7.7K，Zephyr 预期大一个数量级——抽象层的账要亲自看一眼）
- 待实测输出
- 坑点：待记
