# 03-zephyr/samples/threads_msgq —— 双线程 + k_msgq
# 对应实验：03-zephyr/labs/02-threads-msgq（对照 02-freertos/labs/02-queue：
# 中断 → 队列 → 任务，下半部思想的 Zephyr 版）
#
# 构建：
#   west build -b qemu_cortex_m3 03-zephyr/samples/threads_msgq
#   west build -t run

cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(threads_msgq)
target_sources(app PRIVATE src/main.c)
