# 02-threads-msgq：双线程 + k_msgq

> 状态：⬜ 代码骨架已建（[03-zephyr/samples/threads_msgq](../../samples/threads_msgq/)，
> QEMU 实测通过）；真机 + 「连发 64+ 字节不丢」压力测试待做。
> 对照：[02-freertos/labs/02-queue](../../../02-freertos/labs/02-queue/README.md)
> （中断 → 队列 → 任务，下半部思想的 Zephyr 版）

- 目标：两个 k_thread + k_msgq 传递消息，中断侧 put、任务侧 get
- API：k_msgq_put / k_msgq_get（对照 xQueueSend / xQueueReceive）
- 验收：与 02-freertos/02 同一份「连发 64+ 字节不丢」测试，两版代码行数 / `.text` 对账

## 骨架实测（qemu_cortex_m3，Ubuntu 24.04）

```bash
west build -b qemu_cortex_m3 -d build-msgq 03-zephyr/samples/threads_msgq
west build -t run -d build-msgq
```

```
*** Booting Zephyr OS build v4.5.0-8089-g9c14df822162 ***
threads_msgq: timer(100ms) -> isr put -> msgq -> consumer
consumer: got 0 (overflow=0)
consumer: got 1 (overflow=0)
...
```

- FLASH **11872 B** / RAM 5504 B（对照 lab 01 hello_world 的 10396 B：msgq + timer 只贵 ~1.4K）
- 结构：`k_timer` handler 跑 ISR 上下文 put（对照 `xQueueSendFromISR`，`K_NO_WAIT` 不能阻塞），
  `K_MSGQ_DEFINE` 静态分配（对照 StaticQueue），consumer 线程 `k_msgq_get(..., K_FOREVER)`

## 坑点（已撞过一次）

- **本 Zephyr 版本 `K_THREAD_DEFINE` 第 9 参是毫秒整数**（内部
  `Z_THREAD_INIT_DELAY_INITIALIZER → SYS_TIMEOUT_MS`），不是 `k_timeout_t`——
  传 `K_NO_WAIT` 会在 `time_units.h` 编出 `k_timeout_t == int` 操作数错误。
  传 `0` 即可。以头文件为准，别背旧文档。
