# 03-zephyr/samples/hello_world —— Zephyr 版 hello world
# 对应实验：03-zephyr/labs/01-hello（与 02-freertos/labs/01-hello-task 对照）
#
# 构建（需先按 labs/README.md 装好 west + Zephyr SDK）：
#   west build -b nucleo_f103rb 03-zephyr/samples/hello_world
#   west flash          # 板载 ST-Link；或 -b qemu_cortex_m3 用 QEMU 跑

cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(hello_world)
target_sources(app PRIVATE src/main.c)
