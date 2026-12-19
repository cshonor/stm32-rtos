# 第 9 章 STM 上的串口输出 —— 章节导航

> 书：第 9 章 STM 上的串口输出（原书 p119–134）
> 对应实验：Cortex-M 交叉（`--target=armv7m-none-eabi -mcpu=cortex-m3 -mthumb -ffreestanding`，
> `-O0`/`-Os`/`-O2` 三档反汇编 + `-fstack-usage` + `llvm-size`）+ macOS 26.6.2 主机侧串口实测

## 板卡实物对照：本节内容在板子哪儿

![NUCLEO-F103RB 板卡标注：①–⑪ 编号，右侧是完整图例](../../hardware/figures/nucleo-f103rb-board-annotated.jpg)

> 同一张板卡实物图按「本节涉及板上哪个位置」放进多篇笔记：上半是 ST-LINK/V2-1 调试器，
> 下半是目标板；红色编号对应右侧图例，橙色虚线框圈住用户 LED。**图就直接在这篇笔记里，已经显示在上面，不用点开**；
> 看不清就把页面放大。上面那行 `![...](...)` 只是告诉阅读器去哪儿找这张图，不是要跳转的链接。

**本节对应：① / ⑩ / ⑨** —— 串口输出经 ① CN1 挂出的 ST-LINK 虚拟串口回 PC；USART2 在 ⑨ 芯片内，引脚 PA2/PA3 从 ⑩ 右侧排针（TX/D1、RX/D0）引出。

## 这一章在讲什么

PC 上 `printf("hello")` 是一行；裸机上它是一整章。因为 `printf` 底下是：

```
printf → (libc) → write(2) → 系统调用 → 内核 tty 驱动 → 串口芯片
```

裸机上**中间三层全没了**，只剩"你 → UART 数据寄存器"。所以本章的实质是：

1. **初始化 UART**：开时钟 → 配引脚复用 → 算波特率 → 使能；
2. **写一个字符**：等 `TXE` → 写 `DR`；
3. **把 `printf` 接过来**：自己写 `mini_printf`（因为没有 libc）。

第 3 步书里讲得轻（它到 `putchar` 就停了），
本仓库补上——**`printf` 可用与否直接决定后面所有实验的调试效率**。

## 只看这一页（速览）

**主线一句话**：PC 上 `printf` 底下有 libc、系统调用、内核驱动三层，裸机上这三层全没了——本章先把"写一个字符"这个原子操作的代价钉死（9.1），把它封装成 `putchar` 契约（9.2）、组装成 `mini_printf` 输出体系（9.3），讲清波特率 / 8N1 / 电平这些约定的来历与误差（9.4），走完初始化四步让板子说出 Hello World（9.5），最后落到 Windows / macOS / Linux 主机侧怎么收（9.6 / 9.7）。

| 小节 | 一句话结论 |
|---|---|
| 9.1 | 字符串输出 = 循环逐字符写、到 `'\0'` 停；等 TXE 的循环 `volatile` 差一个，`-Os` 下变成"只读一次 + 无限自跳"的死锁 |
| 9.2 | `putchar` 是"给我一个字节、保证送出去"的契约（返回 `int` 是为了装 `EOF`）；流式发送等 TXE，关串口前必须等 TC，否则丢最后一个字节 |
| 9.3 | 自写 `mini_printf` 实测 340 字节 Flash、40 字节栈、零外部依赖；真正的成本是时间（115200 下每字节 86.8 µs 且 CPU 空转）；`put_uint` 必须用 `do-while` |
| 9.4 | 8N1、9600/115200 都是历史化石；整数分频必然带来波特率误差（理论极限 5%，工程取 2%）；RS-232 是 ±12 V 反相，直连 MCU 会烧芯片 |
| 9.5 | 初始化四步（时钟→引脚→BRR→CR1）顺序固定、漏一步静默失败；M3 有 `udiv`、M0 没有，波特率分频要在编译期算成常量；NUCLEO-F103RB 接 ST-Link 的是 USART2 不是 USART1。代码自测 Q4 另给寄存器版完整代码 + `SystemClock_72MHz()` 配置段，逐行对上 MMIO 地址与知识点 |
| 9.6 | Windows 要装 STSW-LINK009 驱动才有 COM 口且号会变；USB CDC 段没有真波特率，但两边仍必须设一致（本节未实测） |
| 9.7 | macOS 连开发板用 `/dev/cu.*` 不用 `tty.*`；实测默认 9600；`stty -f` 设完即失效，要用 `screen /dev/cu.xxx 115200` 打开时指定 |

**本章最容易踩的坑**：

- 等 TXE 的循环漏写 `volatile`：`-Os` 下被改成"只读一次 + 无限自跳"，真机只发出第一个字符就卡死（9.1）
- 只等 TXE 就关串口：最后一个字节还在移位寄存器里没上线路，日志尾部丢失（9.2）
- `put_uint` 用 `while` 而不是 `do-while`：`v==0` 时输出空串，只在边界值暴露（9.3）
- 按 72 MHz 算 BRR 而实际跑 8 MHz：实际波特率 12800，差 9 倍，主机满屏乱码（9.4）
- 漏开外设时钟是裸机第一号静默失败；且 NUCLEO 板载 USB 口接的是 USART2（PA2/PA3），用 USART1 永远收不到（9.5）
- 以为两边要先把 RCC 时钟同步好才能串口通信：UART 异步、无时钟线，**各自配各自的 RCC 与波特率**，靠起始位用本地时钟重新对齐；SPI 的 SCK 也只是主机外设输出的信号，不是改从机 RCC（9.5、[21.1](../21-clock-tree/21.1~21.2-时钟树原理-为什么外设时钟要先开.md#211-时钟树原理为什么-8-mhz-晶振能跑-72-mhz)、24.4）
- 把 `USARTDIV ≈ 468.75` 的整数部分 `0x1D4` 直接写进 BRR：BRR 是 12 位整数 + 4 位小数，正确是 `(468<<4)|12 = 0x1D4C`；只写 `0x1D4` 得到 153846 baud、差 16 倍（9.4、9.5 Q4）
- `GPIOA->CRH &= 0xFFFFF0FF` 清的是 PA10 那 4 位，PA9 复位值 `0x4` 被或成 `0xF`（复用开漏）；无 `volatile` 的 500000 次空延时循环被 `-Os` 整段删除（9.5 Q4 有 CRH 链与反汇编对照）

## 小节清单

| 小节 | 标题 | 笔记 |
|---|---|---|
| 9.1 | 一次写一个字符的字符串 | [9.1-一次写一个字符的字符串](9.1~9.3-一次写一个字符的字符串-定义我们的putchar-串行输出.md#91-一次写一个字符的字符串) |
| 9.2 | 定义我们的 putchar | [9.2-定义我们的putchar](9.1~9.3-一次写一个字符的字符串-定义我们的putchar-串行输出.md#92-定义我们的-putchar) |
| 9.3 | 串行输出 | [9.3-串行输出](9.1~9.3-一次写一个字符的字符串-定义我们的putchar-串行输出.md#93-串行输出) |
| 9.4 | 串行通信简史 | [9.4-串行通信简史](9.4~9.7-串行通信简史-串口HelloWorld-Windows与设备通信-Linux和macOS与设备通信.md#94-串行通信简史) |
| **9.5** | **串口 Hello World** | **[9.5-串口HelloWorld](9.4~9.7-串行通信简史-串口HelloWorld-Windows与设备通信-Linux和macOS与设备通信.md#95-串口-hello-world)（本章核心）** |
| 9.6 | Windows 与设备通信 | [9.6-Windows与设备通信](9.4~9.7-串行通信简史-串口HelloWorld-Windows与设备通信-Linux和macOS与设备通信.md#96-windows-与设备通信) |
| 9.7 | Linux 和 macOS 与设备通信 | [9.7-Linux和macOS与设备通信](9.4~9.7-串行通信简史-串口HelloWorld-Windows与设备通信-Linux和macOS与设备通信.md#97-linux-和-macos-与设备通信) |

> 说明：本章小节**页码未从目录页逐条核对**（只知整章 p119–134），故不列单节页码。
> 9.6（Windows）**未在本机实测**（本机 macOS），已在篇首标注；9.7 的 macOS 部分是实测的。

## 与书的差异（重要）

| 书 | 我 |
|---|---|
| 9.1 讲"字符串逐字符写" | 补上代价实测：`volatile` 差一个，**`-Os` 下变成"只读一次 + 无限自跳"（死锁）**，不是"循环被删掉" |
| 9.2 讲"我们的 putchar" | 补上 TXE vs TC 的区分（**关串口前必须等 TC**，否则丢最后一个字节） |
| 9.3 讲"串行输出" | 补上数字：整条输出链路 **340 字节 Flash、40 字节栈、`llvm-nm -u` 零依赖** |
| 9.4 讲历史 | 补上**全波特率误差表**（8 MHz / 72 MHz × 8 档），并给出 5% 极限的推导 |
| 9.5 讲初始化 | 补上 M3/M0 除法指令对照实测：**M3 有 `udiv`，M0 没有**（要 `__aeabi_uidiv`） |
| 9.5 用 USART1 | 指出 **NUCLEO-F103RB 上是 USART2(PA2/PA3) 接 ST-Link**，USART1 收不到 |
| 9.5 讲初始化 | 补上 `stm32f10x.h` 寄存器版完整代码 + `SystemClock_72MHz()` 带注释配置段，逐行映射到 MMIO 地址与知识点，并修掉 BRR / CRH 掩码 / 空循环三处写法（代码自测 Q4） |
| 书讲 `putchar` 就停 | 补上 `mini_printf` 的完整实现与 `do-while` 的 `v==0` 边界 |
| 9.6/9.7 讲工具操作 | macOS 部分实测：`/dev/cu.usbmodem2103`、**默认 9600**、`screen` 自带、`stty -f` 不持久 |

## 核心实测数据（本章的锚点）

```
① volatile 差一个的代价（-Os，Cortex-M3）
volatile 版：
       8: 680a   ldr  r2, [r1]        ← 32 位读，在循环体内
       a: 0612   lsls r2, r2, #0x18
       c: d5fc   bpl  0x8             ← 真循环
       e: 6048   str  r0, [r1, #0x4]
非 volatile 版：
      1a: 780a   ldrb r2, [r1]        ← ⚠ 窄化成 8 位读，且只读一次
      1e: bf44   itt  mi
      20: 6048   strmi r0, [r1, #0x4]
      24: e7fe   b    0x24            ← 不满足 → 跳自己，永久死锁

② 输出链路成本（-Os）
llvm-size:  text=340 B  data=0  bss=0      （-O0: 548 B）
llvm-nm -u: （空 —— 零外部依赖）
-fstack-usage: mini_printf 40 B, put_uint 24 B   （-O0: 48 / 48 / uart1_putc 4）

③ 波特率误差（Python 按 RM0008 算）
8 MHz  : 9600 +0.04% | 115200 +0.64% | 460800 +2.12% ⚠ | 921600 -3.55% ⚠
72 MHz : 9600  0.00% | 115200  0.00% | 921600 +0.16% ✅
误配   : 以为 72 MHz 写 BRR=625，实际 8 MHz → 12800 baud（差 9 倍，满屏乱码）

④ 除法指令（同一行 BRR 计算）
cortex-m3: udiv ×1，llvm-nm -u 无未定义符号   ← M3 有硬件除法
cortex-m0: udiv ×0，U __aeabi_uidiv + bl      ← M0 没有

⑤ uart1_init: 28 条指令（-Os）
     时钟 → movw/movt + ldr/orrs/str
     引脚 → 4 组 ldr/bic|orr/str（读-改-写）
     BRR  → add.w (pclk+baud/2) → udiv → str
     CR1  → movw + str

⑥ 主机侧（macOS 26.6.2 实测）
/dev/cu.usbmodem2103  存在（crw-rw-rw- root wheel）
stty -a < /dev/cu.usbmodem2103 → speed 9600 baud; cs8 -parenb -cstopb -crtscts
stty -f ... 115200 之后再看 → 仍是 9600（关闭即重置）
which screen → /usr/bin/screen（系统自带）；minicom 未装；pyserial 未装
```

## 读完本章你应该能回答

- `volatile` 差一个，`uart1_putc` 会变成什么？（不是"循环消失"——是**只读一次 + 死锁**）
- `TXE` 和 `TC` 有什么区别？关串口前该等哪个？
- 115200 8N1 下，发一个字节要多久？一行 40 字符的日志要多久？
- 自己写 `mini_printf` 占多少 Flash / 栈？有没有外部依赖？
- 波特率误差的安全上限是多少？怎么推导出来的？
- 为什么 8 MHz 下 115200 有 0.64% 误差，而 72 MHz 下是 0？
- M3 和 M0 在"算波特率"这件事上差在哪？
- `put_uint` 为什么必须用 `do-while`？
- 初始化四步漏任意一步，分别是什么现象？
- NUCLEO-F103RB 上到底哪个 USART 接到板载 USB 口？
- macOS 上为什么要用 `/dev/cu.*` 而不是 `/dev/tty.*`？

## 前置 / 后续

- 前置：[第 4 章 数字和位操作](../04-numbers-and-bitops/README.md)（位操作、读-改-写）、
  [第 5 章 决策和控制语句](../05-control-flow-button/README.md)（`volatile` 等待循环）、
  [第 6 章 数组、指针和字符串](../06-arrays-pointers-strings/README.md)（`'\0'` 与字符串）、
  [第 8 章 复杂数据类型](../08-complex-types/README.md)（把裸地址宏换成寄存器结构体）
- 后续：[ch10 中断](../10-interrupts/10.1~10.5-轮询与中断-串口IO中断-中断例程-用缓冲区提速-完整程序.md#104-用缓冲区提速)（**接收必须走中断 + 环形缓冲**）、
  [11.1 内存模型](../11-linker/11.1~11.3-编译和链接的内存模型-链接过程-链接器定义的符号.md#111-编译和链接的内存模型)（`.rodata` 里的日志字符串）、
  [ch19 SysTick](../19-systick-and-timer/19.1~19.3-SysTick是内核自带的心跳-配置成1ms心跳-g_ms与回绕安全的时间比较.md#193-g_ms-与回绕安全的时间比较)（给日志加毫秒时间戳）
- 横向：[12.4 条件编译](../12-preprocessor/12.4~12.6-条件编译-定义符号的位置-命令行定义的符号.md#124-条件编译)（`__FILE__`/`__LINE__` 的 Flash 代价）
- **LDD- 侧**：Linux 的 `printk` → 串口驱动 → `uart_driver`，
  层次和本章完全对应，只是中间几层是内核写的。
