# A.1~A.3（3 篇合并 · project-checklist）

> 本篇由原 A.1、A.2、A.3 共 3 篇合并而成（2026-12-19），**内容未删减**；
> 各小节保留原标题与结构，全仓引用已重定向到对应锚点。
> 导航：[章目录](README.md)

## 本篇目录

- [A.1](#a1-项目创建清单)
- [A.2](#a2-清单每步的实测数据)
- [A.3](#a3-做错会怎样)

---

# A.1 项目创建清单

> 书：附录「项目创建清单」（原书 p243）
> 下一篇：[A.2 清单每步的实测数据](#a2-清单每步的实测数据)
> 对应实验：本次**从零实测**（`/tmp/applab` 里真的建了一个能链出 `.bin` 的最小工程）

## 板卡实物对照：本节内容在板子哪儿

![NUCLEO-F103RB 板卡标注：①–⑪ 编号，右侧是完整图例](../../hardware/figures/nucleo-f103rb-board-annotated.jpg)

> 同一张板卡实物图按「本节涉及板上哪个位置」放进多篇笔记：上半是 ST-LINK/V2-1 调试器，
> 下半是目标板；红色编号对应右侧图例，橙色虚线框圈住用户 LED。**图就直接在这篇笔记里，已经显示在上面，不用点开**；
> 看不清就把页面放大。上面那行 `![...](...)` 只是告诉阅读器去哪儿找这张图，不是要跳转的链接。

**本节对应：① / ② / ③ / ⑧** —— 清单起点是 ① 接线并确认 ② LD1、③ U2 被识别，验收终点是 ⑧ 灯按预期闪烁。

## 书这一节讲什么

⚠ **诚实前提**：原书 p243 的清单原文**我手头没有**（无电子版），
所以**不声称"这就是书里的那张清单"**。

我能负责任地写的是：**本仓库实际建一个裸机项目时走过的每一步**——
每一步的命令、产物、尺寸都在 [A.2](#a2-清单每步的实测数据) 里实测过。
按 [18.1](../18-next-steps/18.1~18.5-学会写作-学会阅读-学会合作与创造性借鉴-有用的开源工具-永不停上学习.md#181-学会写作) 的纪律：**只记我实测的**。

一句话概括清单的作用：

> **裸机项目没有"新建工程向导"帮你把该有的东西都放好。
> 少一样东西，链接器多半不会报错，而是让你上电后得到一个静默死掉的板子。**

## 一、九步清单

| # | 步骤 | 产物 | 漏了会怎样（实测见 [A.3](#a3-做错会怎样)） |
|---|---|---|---|
| 1 | 定芯片与内存布局 | Flash/RAM 起始与长度 | RAM 越界，跑飞 |
| 2 | 写链接脚本（`ENTRY` + `KEEP`） | `linker.ld` | ⭐ 漏 `KEEP` → **向量表被删**，入口变 `0x8000001` |
| 3 | 写启动文件（向量表 + `Reset_Handler`） | `startup.c/.S` | 没有栈指针，第一条指令就崩 |
| 4 | `Reset_Handler` 里**搬 `.data`、清 `.bss`** | —— | 全局变量初值是 RAM 随机值 |
| 5 | 写应用 `main.c` | `main.c` | —— |
| 6 | 编译（`-ffreestanding -nostdlib` …） | `.o` | 拉进 host libc → 链接失败 |
| 7 | 链接（`--gc-sections` + `-Map`） | `.elf` + `.map` | ⭐ `--gc-sections` 会**删掉没被引用的 ISR** |
| 8 | 生成 `.bin` | `.bin` | —— |
| 9 | **校验**（向量表前两项 + 入口地址 + 尺寸） | 校验输出 | 烧进去才发现是坏的 |

⚠ 第 9 步是**最容易被跳过的一步**，也是本篇认为最该写进清单的一步——
见 [A.2](#a2-清单每步的实测数据) 的步骤 8。

## 二、第 1 步：内存布局先定死

```
STM32F103RB（NUCLEO-F103RB）
  Flash : 0x08000000, 128 KB
  RAM   : 0x20000000,  20 KB
  _estack = 0x20000000 + 20K = 0x20005000
```

⚠ **这个数字必须对**。实测里 `_estack` 被写进向量表第 0 项，
`app.bin` 的头 4 个字节就是 `00 50 00 20`（小端 = `0x20005000`）——
**上电第一件事就是把它装进 SP**，写错就是栈落在 Flash 里。

## 三、第 2 步：链接脚本的两个必写项

```ld
ENTRY(Reset_Handler)                     /* ⭐ 不写：ELF 入口变 0x0，只给 warning */
MEMORY { FLASH (rx) : ORIGIN = 0x08000000, LENGTH = 128K
         RAM  (rwx) : ORIGIN = 0x20000000, LENGTH =  20K }
_estack = ORIGIN(RAM) + LENGTH(RAM);
SECTIONS {
  .vectors : { KEEP(*(.vectors)) } > FLASH   /* ⭐ 不写 KEEP：向量表被 gc 删掉 */
  .text    : { *(.text*) *(.rodata*) } > FLASH
  .data    : AT(_sidata) { _sdata = .; *(.data*) _edata = .; } > RAM
  .bss     : { _sbss = .; *(.bss*)  _ebss = .; } > RAM
  _sidata = LOADADDR(.data);
}
```

实测证据（两个必写项各自独立）：

| 漏掉 | 结果 |
|---|---|
| 漏 `ENTRY(Reset_Handler)` | `ld.lld: warning: cannot find entry symbol _start` → **ELF 入口 = `0x0`**；加回后 `0x8000015` |
| 漏 `KEEP` | `g_vectors` **从符号表里消失**，尺寸 226 → **206 B**，入口变 `0x8000001` |

⚠ 两者都**不报错**，只给 warning 或者干脆静默——这就是必须写进清单的原因。

（本仓库 `01-stm32/labs/00-toolchain-clang/linker.ld` 第 10 行、
`01-stm32/labs/01-bare-metal/linker.ld` 第 12 行都有 `ENTRY(Reset_Handler)`，
`Makefile` 里也有 `check-lds` / `check-nokeep` 目标专门检查这两项。）

## 四、第 3/4 步：启动文件必须做的三件事

```c
void Reset_Handler(void){
    unsigned long *src=&_sidata, *dst=&_sdata;
    while (dst < &_edata) *dst++ = *src++;       /* ① 把 .data 初值从 Flash 搬到 RAM */
    for (dst=&_sbss; dst < &_ebss;) *dst++ = 0;  /* ② 把 .bss 清零 */
    main();                                       /* ③ 进 main */
    for(;;){}
}
```

⚠ **全局变量不是"生来就有初值"的**——
`uint32_t g_init = 0x1234;` 的初值存在 **Flash** 里（`.data` 的加载地址 `_sidata`），
运行时地址却在 RAM。不搬，读到的就是上电随机值。

实测：不搬 `.data`/不清 `.bss` 的版本**照样能链接成功**（`text 72 / data 20 / bss 8 = 100 B`），
符号表看着也正常（`g_init` 在 `0x20000000`、`g_zero` 在 `0x20000004`）——
**链接器一点都不会提醒你**。

## 坑点

| 坑 | 原书怎么说 | 实际是什么（实测） |
|---|---|---|
| "新建工程向导会帮你准备好一切" | 附录给清单 | ⚠ 本仓库用 clang + `ld.lld`，**没有向导**；9 步全手工，每步漏了都静默 |
| "链接脚本写个 `SECTIONS` 就行" | —— | ❌ 实测漏 `ENTRY` → 入口 `0x0`（只 warning）；漏 `KEEP` → **向量表被删**（226→206 B） |
| "全局变量会自动初始化" | —— | ❌ 靠 `Reset_Handler` 搬 `.data`、清 `.bss`；不搬**链接照样成功** |
| "编译能过就是对的" | —— | ❌ 实测：漏 `-mthumb`、漏 `-mcpu` **都不报错**（`armv7m-none-eabi` target 已隐含 Thumb） |
| "`--gc-sections` 只是省空间" | —— | ⚠ 它会**删掉没被引用的 ISR**（[19.3](../19-systick-and-timer/19.1~19.3-SysTick是内核自带的心跳-配置成1ms心跳-g_ms与回绕安全的时间比较.md#193-g_ms-与回绕安全的时间比较) 实测 `SysTick_Handler` 消失） |

## 衔接

- **下一篇**：[A.2 清单每步的实测数据](#a2-清单每步的实测数据)。
- **失败手册**：[A.3 做错会怎样](#a3-做错会怎样)。
- **实操**：[`01-stm32/labs/01-bare-metal`](../labs/01-bare-metal/README.md) 是这份清单的完整版落地。
- **链接器**：[11 链接器](../11-linker/README.md) 把 `linker.ld` 逐行展开。

## 代码自测

<details>
<summary>Q1：为什么清单里要专门列"校验"这一步？</summary>

因为**前面的每一步漏了都不会报错**。实测四个例子：

| 漏掉的东西 | 链接器的反应 |
|---|---|
| `ENTRY(Reset_Handler)` | 一条 **warning**，产物照出 |
| `KEEP(*(.vectors))` | **什么都没有**，向量表静默消失 |
| 不搬 `.data` / 不清 `.bss` | **什么都没有**，链接成功 |
| 向量表不写 ISR | **什么都没有**，ISR 被 gc（[19.3](../19-systick-and-timer/19.1~19.3-SysTick是内核自带的心跳-配置成1ms心跳-g_ms与回绕安全的时间比较.md#193-g_ms-与回绕安全的时间比较)） |

**四件事里三件是静默的。** 唯一会说话的那件（漏 `ENTRY`）说的还是 warning，
而 warning 在长输出里很容易被忽略。

所以校验这一步不是"锦上添花"，是**唯一能拦住这些错误的环节**。
最低限度的三项校验（都有实测脚本，见 [A.2](#a2-清单每步的实测数据) 步骤 8）：

```sh
# ① 向量表第 0 项 = SP，必须落在 RAM 区间内
# ② 向量表第 1 项 = Reset_Handler，必须为奇数（Thumb 标志）且落在 Flash
# ③ ELF 入口地址 ≠ 0
```

⚠ 这三项**只花几秒**，但能拦住本篇列出的大部分失败模式。
本仓库 `01-stm32/labs/01-bare-metal` 里的 `check_vectors.py` + `make check-lds`
就是把它们固化成自动化检查。
</details>

<details>
<summary>Q2：附录这种"一页纸"的内容，值得单独写笔记吗？</summary>

**值得，而且它可能是全书最常用的一页。**

技术章节讲的是"某个机制怎么工作"，你**理解了之后就不会再翻**；
清单讲的是"每次开工都要走一遍的流程"，你**每次新建项目都要翻**。

本仓库的现状正好说明这点：

| 内容 | 状态 |
|---|---|
| ch11 链接器 | 已拆 6 篇，理解了就不再翻 |
| **建项目的 9 步** | ⚠ **每次新建目录都要重走一遍**，而且我实测发现**漏了 4 处都不报错** |

更关键的是：清单是**唯一会被"实际执行"检验的内容**。
写技术笔记时"我以为我懂了"可以混过去；
写清单时"我照着做了一遍"是硬判据——
**做不完就是没写完。**

⚠ 反过来，清单也最容易**过时**：工具换版本、路径变了、某个 flag 改名了，
清单就废了。所以本篇每条都附上**实测命令**，
下次照着跑一遍就知道还成不成立——**清单要能自证。**
</details>

<details>
<summary>Q3：我照着这份清单建了个项目，链接时 warning 说找不到 _start，要紧吗？</summary>

**要紧，但 `.bin` 可能照样能用——这正是它危险的地方。**

实测对照：

```
漏 ENTRY(Reset_Handler):
  ld.lld: warning: cannot find entry symbol _start; not setting start address
  Entry point address: 0x0                  ← ⚠

加上 ENTRY(Reset_Handler):
  （无警告）
  Entry point address: 0x8000015            ← ✅
```

**为什么 `.bin` 没事**：`llvm-objcopy -O binary` 是按**地址**把段抽出来拼的，
不看 ELF 头里的 entry 字段。而芯片上电也是读 `0x08000000` 的头两个字
（SP + Reset_Handler），**同样不看 entry**。

**那什么时候出事**：

| 场景 | 后果 |
|---|---|
| `openocd` / 调试器按 ELF 入口下断点 | 跳到 `0x0`，**断不到 `Reset_Handler`** |
| 某些烧录工具校验 ELF 头 | 直接拒绝烧录 |
| `objdump -d` 从入口开始反汇编 | 输出为空/错乱 |
| 有人后来加了 `ENTRY` 但写错符号名 | 入口指向别的函数，**不看 warning 根本发现不了** |

**对策**：链接脚本第一行就写 `ENTRY(Reset_Handler)`，
并且把"入口地址 ≠ 0"加进校验脚本。
**别习惯性地忽略 warning**——裸机上的 warning 经常是"链接器在告诉你它没看懂你的意图"。
</details>


---

# A.2 清单每步的实测数据

> 书：附录「项目创建清单」（原书 p243）
> 上一篇：[A.1 项目创建清单](#a1-项目创建清单) ｜ 下一篇：[A.3 做错会怎样](#a3-做错会怎样)
> 对应实验：本次**从零实测**——在 `/tmp/applab` 里真的建了一个能链出 `.bin` 的最小工程
> 工具链：clang 23.1.0 + ld.lld 23.1.0（micromamba `cdev`），目标 `armv7m-none-eabi -mcpu=cortex-m3`

## 板卡实物对照：本节内容在板子哪儿

![NUCLEO-F103RB 板卡标注：①–⑪ 编号，右侧是完整图例](../../hardware/figures/nucleo-f103rb-board-annotated.jpg)

> 同一张板卡实物图按「本节涉及板上哪个位置」放进多篇笔记：上半是 ST-LINK/V2-1 调试器，
> 下半是目标板；红色编号对应右侧图例，橙色虚线框圈住用户 LED。**图就直接在这篇笔记里，已经显示在上面，不用点开**；
> 看不清就把页面放大。上面那行 `![...](...)` 只是告诉阅读器去哪儿找这张图，不是要跳转的链接。

**本节对应：① / ③ / ⑨** —— openocd 读到的 DPIDR / device id 是 ⑨ 那颗芯片的「身份证」，通信通路是 ① → ③ → SWD。

## 书这一节讲什么

**这一篇是 [A.1](#a1-项目创建清单) 那 9 步的实测证据。**
每一步都给：命令、产物、真实数字。

⚠ 前提同 A.1：原书 p243 原文手头没有，
所以这里的清单是**本仓库实际走过的步骤**，不是"复述书里的清单"。

## 一、实测产物规模（先有个整体印象）

| 文件 | 行数 | 说明 |
|---|---|---|
| `linker.ld` | **10** | `ENTRY` + `MEMORY` + 4 个 `SECTIONS` |
| `startup.c` | **15** | 向量表 + `Reset_Handler`（搬 `.data` / 清 `.bss`） |
| `main.c` | **12** | 开 GPIOA 时钟 + PA5 翻转 |

**三个文件 37 行就能得到一个能烧的 `.bin`。** 这就是裸机项目的"最小骨架"。

## 二、逐步实测输出

```
### 步骤 4：编译
  ✅ startup.o     1616 B
  ✅ main.o        1280 B

### 步骤 5：链接（ld.lld -T linker.ld --gc-sections -Map=app.map）
   text    data     bss     dec     hex   filename
    210      16       0     226      e2   app.elf

### 步骤 7：生成 .bin
  app.bin = 228 B
```

⚠ **注意 `llvm-size` 的三列不是你以为的三列**。用 `-A` 看分节明细才准：

```
section             size        addr
.vectors              16   0x08000000     ← 向量表，被算进 "data" 列
.text                194   0x08000010
.ARM.exidx            16   0x080000D4     ← 异常回溯表，被算进 "text" 列
.data                  0   0x20000000
.bss                   0   0x20000000
```

所以 Berkeley 格式里的 `text 210 = .text 194 + .ARM.exidx 16`、
`data 16 = .vectors 16`——**.vectors 不带 `SHF_EXECINSTR`，被归到 data**。
第一次看会以为"我的代码有 16 字节数据在 RAM 里"，其实它们在 Flash 最前面。

## 三、⭐ 步骤 8：三项校验（本篇最该抄走的一段）

```
Contents of section .vectors:
 8000000 00500020 15000008 11000008 11000008  .P. ............

  向量表 [0] = 0x20005000   （_estack = 0x20000000 + 20K）
  向量表 [1] = 0x08000015   （Reset_Handler）
  SP 合法（在 RAM 内）      : True
  Reset 合法（Thumb 位为 1）: True
```

| 校验项 | 期望 | 实测 | 为什么 |
|---|---|---|---|
| 向量表 [0] = SP | 落在 RAM 区间内 | `0x20005000` ✅ | 上电第一个装进 SP 的值 |
| 向量表 [1] = Reset | **必须是奇数** | `0x08000015` ✅ | 最低位是 Thumb 标志；偶数 → HardFault |
| 向量表 [1] 落点 | 在 Flash 起始附近 | `0x08000015` ✅ | 越界说明链接脚本写错 |
| ELF 入口 | **≠ 0** | 带 `ENTRY` 时 `0x8000015` ✅ | 见 [A.1](#a1-项目创建清单) |

## 四、⭐ 实测：`--gc-sections` 与 `.ARM.exidx` 各值多少字节

同一个工程，四种链接配置：

| 配置 | text+data | 差 |
|---|---|---|
| ① 基线（`--gc-sections`） | **226 B** | —— |
| ② 去掉 `--gc-sections` | **242 B** | +16 B |
| ③ 编译时加 `-fno-unwind-tables` | **226 B** | ⚠ **0 B，没用** |
| ④ 链接脚本 `/DISCARD/` 掉 `.ARM.exidx` | **210 B** | **−16 B** |

两个结论：

1. **`--gc-sections` 在这个小程序上省 16 B**（242 → 226）——
   省的是没被引用的段；工程越大省得越多；
2. ⚠ **`-fno-unwind-tables` 实测无效**：`.ARM.exidx` 那 16 B **还在**。
   要真正去掉它，得在链接脚本里写 `/DISCARD/ : { *(.ARM.exidx) *(.ARM.attributes) }`。

⚠ **但别急着 `/DISCARD/`**：`.ARM.exidx` 是异常回溯表，
去掉它**会让栈回溯失效**（调试 HardFault 时看你不出调用栈）。
这 16 B 换来的是"崩溃时能定位"，**通常值得**。

## 五、完整可复现脚本

```sh
mkdir -p /tmp/applab && cd /tmp/applab
CL=/Users/a0000/micromamba/envs/cdev/bin/clang
LD=/Users/a0000/micromamba/envs/cdev/bin/ld.lld
CF="--target=armv7m-none-eabi -mcpu=cortex-m3 -mthumb -Os -ffreestanding -nostdlib -ffunction-sections -fdata-sections"

# 2. linker.ld（10 行，含 ENTRY + KEEP）       ← 内容见 A.1 第三节
# 3. startup.c（15 行，向量表 + Reset_Handler） ← 内容见 A.1 第四节
# 5. main.c
$CL $CF -c startup.c -o startup.o       # 1616 B
$CL $CF -c main.c    -o main.o          # 1280 B

# 7. 链接
$LD -T linker.ld --gc-sections -Map=app.map -o app.elf startup.o main.o
llvm-size app.elf          # text 210 / data 16 / bss 0 = 226

# 8. 生成 .bin
llvm-objcopy -O binary app.elf app.bin   # 228 B

# 9. 校验
llvm-objdump -s -j .vectors app.elf      # 头 8 字节 = SP + Reset_Handler
llvm-readelf -h app.elf | grep -i entry  # 必须 ≠ 0
```

## 坑点

| 坑 | 原书怎么说 | 实际是什么（实测） |
|---|---|---|
| "`text/data/bss` 就是代码/数据/未初始化" | —— | ⚠ 实测 **`.vectors` 被算进 `data`**（16 B 在 Flash 最前面），**`.ARM.exidx` 被算进 `text`** |
| "`.bin` 大小 = `text+data`" | —— | ❌ 实测 **226 vs 228**，差 2 B（对齐填充） |
| "`-fno-unwind-tables` 能去掉 `.ARM.exidx`" | —— | ❌ 实测**没用**（仍 16 B）；要用链接脚本 `/DISCARD/` 才去掉（→ 210 B） |
| "`--gc-sections` 就是省空间" | —— | ⚠ 实测省 16 B，但它**同时会删掉没被引用的 ISR**（[A.3](#a3-做错会怎样)） |
| "去掉 `.ARM.exidx` 是纯赚" | —— | ⚠ 省 16 B，但**栈回溯失效**——HardFault 时定位变难 |

## 衔接

- **上一篇**：[A.1 项目创建清单](#a1-项目创建清单)。
- **下一篇**：[A.3 做错会怎样](#a3-做错会怎样)——本篇每步"漏了"的实测后果。
- **链接器展开**：[11 链接器](../11-linker/README.md)。
- **真机版**：[`01-stm32/labs/01-bare-metal`](../labs/01-bare-metal/README.md)（烧录 Verified OK）。

## 代码自测

<details>
<summary>Q1：为什么 .bin 是 228 B 而 size 报 226 B？</summary>

**对齐填充。** `llvm-size` 报的是各 `SECTIONS` 里内容的字节数总和
（`16 + 194 + 16 = 226`），而 `.bin` 是**从最低地址到最高地址的连续字节**——
中间/末尾的对齐 padding 也算进去了：

```
.vectors   0x08000000 + 16 → 0x08000010
.text      0x08000010 + 194 → 0x080000D2   ← 194 结束在 0xD2
.ARM.exidx 对齐到 4 字节 → 0x080000D4 + 16 → 0x080000E4
                                   0xE4 - 0x00 = 228
```

`0xD2 → 0xD4` 之间那 2 字节就是 padding。

⚠ **算 Flash 占用要按 `.bin` 的大小算，不是按 `size` 的和**——
`size` 会低估。反过来，如果链接脚本里有**地址跳跃**
（比如把某段强制放到 `0x08010000`），`.bin` 会突然变得巨大
（因为它要填满中间的空），**那种情况要看 `.map` 或按段分别抽**。
</details>

<details>
<summary>Q2：.ARM.exidx 到底是什么？裸机上真需要吗？</summary>

**它是 ARM EABI 的异常回溯表**（Exception Index Table），
给栈回溯（unwinding）用的——调试器靠它把"一串地址"还原成"调用栈"。

实测数据：

```
.ARM.exidx    16 B    ← 占 text 列，llvm-size 把它算进 "text"
去掉它：226 B → 210 B（省 16 B）
```

**留着的好处**：HardFault 时 `bt` 能看到调用栈。
裸机上 HardFault 是最常见的崩溃，**能看到调用栈价值很大**。

**去掉的好处**：省 16 B。

| 项目类型 | 建议 |
|---|---|
| 学习 / 调试阶段 | **留着**（16 B 换可定位性，血赚） |
| 量产且 Flash 极紧（如 F030R8 的 64 KB 已经见底） | 可以去掉，但要接受"崩溃只能看寄存器" |
| 用了 `-fno-exceptions` 的 C++ 项目 | 本来就没意义，去掉 |

⚠ **实测踩到的坑**：`-fno-unwind-tables` **去不掉它**（实测仍 16 B）。
要去掉只能靠链接脚本：

```ld
/DISCARD/ : { *(.ARM.exidx) *(.ARM.attributes) }
```

**判据**：先看你的 Flash 预算剩多少。
128 KB 的 F103RB 上 16 B 毫无意义，**留着**；
如果是在 16 KB 的芯片上抠字节，再考虑去掉。
</details>

<details>
<summary>Q3：--gc-sections 到底删了什么？怎么知道它删了不该删的？</summary>

**删的是"从入口点不可达"的段。** 实测这次工程：

```
有 --gc-sections : 226 B
无 --gc-sections : 242 B      → 删掉了 16 B
```

**怎么知道它删了什么**——两个办法：

```sh
# ① 链接时打印被删的段
ld.lld -T linker.ld --gc-sections --print-gc-sections -o app.elf startup.o main.o
#   removing unused section ...

# ② 链完之后查符号表（最实用）
llvm-nm app.elf | grep -E 'Handler|main'      # ISR 还在不在
```

⚠ **必须查的是 ISR**。实测这次工程里：

```
08000010 T Default_Handler
08000014 T Reset_Handler
0800006c T main
→ SysTick_Handler 是否被 gc：已被删除       ← ❌
```

`main.c` 里明明写了 `SysTick_Handler`，但它**没被写进向量表**（向量表只有 4 项），
于是 `--gc-sections` 认为"没人引用它" → 删掉。
这和 [19.3](../19-systick-and-timer/19.1~19.3-SysTick是内核自带的心跳-配置成1ms心跳-g_ms与回绕安全的时间比较.md#193-g_ms-与回绕安全的时间比较) 的发现是同一个坑。

**检查清单**（每次链完都该过一遍）：

1. 所有 ISR 的名字都在符号表里吗？
2. 向量表（`g_vectors`）还在吗？（漏 `KEEP` → 整个被删，见 [A.3](#a3-做错会怎样)）
3. 尺寸比上次小了？**小了不一定是好消息**，先确认不是删错了东西。
</details>


---

# A.3 做错会怎样

> 书：附录「项目创建清单」（原书 p243）
> 上一篇：[A.2 清单每步的实测数据](#a2-清单每步的实测数据)
> 对应实验：本次**逐条实测**（每个"做错的版本"都真的编/链了一遍，记录真实输出）

## 书这一节讲什么

**一篇"失败模式对照表"。**
[A.1](#a1-项目创建清单) 给清单、[A.2](#a2-清单每步的实测数据) 给正确路径的实测，
本篇给**每一步做错时的真实后果**。

为什么值得单独一篇？因为实测下来**大部分错误都不报错**：

| 做错的事 | 链接器的反应 |
|---|---|
| 漏 `ENTRY(Reset_Handler)` | 一条 **warning** |
| 漏 `KEEP(*(.vectors))` | **静默** |
| 向量表不写 ISR | **静默** |
| 不搬 `.data` / 不清 `.bss` | **静默** |
| 漏 `-mthumb` | **静默**（而且实测无影响） |
| 漏 `-mcpu=cortex-m3` | **静默**（编译通过） |

**六条里五条是静默的。** 这就是清单这类笔记存在的理由。

## 一、⭐ 失败①：链接脚本 `.vectors` 漏 `KEEP`

```ld
.vectors : { *(.vectors) } > FLASH      /* ❌ 少了 KEEP */
```

实测结果：

```
g_vectors 还在吗: ❌被删
ELF 入口: Entry point address: 0x8000001      ← ⚠ 基线是 0x8000015
尺寸: 206 B（基线 226）                        ← 少了 20 B
```

**整个向量表被 `--gc-sections` 删掉了**（16 B 表 + 4 B 差异）。

后果链：

1. `--gc-sections` 从 `ENTRY` 出发做可达性分析，**向量表没人"调用"**——
   它是被硬件读的，链接器不知道；
2. 向量表一删，`Reset_Handler` 就被放到了 `0x08000000`（Flash 最开头）；
3. 于是 `0x08000000` 处放的是**指令而不是 SP**——
   上电后 `SP = 那条指令的值`，**第一条 `push` 就飞了**。

⚠ **最阴险的一点**：entry 变成 `0x8000001` 看起来"很正常"（奇数、在 Flash 里），
尺寸还**变小了 20 B**，像"优化得不错"。只有上电才知道是坏的。

✅ **对策**：`KEEP(*(.vectors))`。本仓库 `Makefile` 里有 `check-nokeep` 目标专门查这个。

## 二、失败②：漏 `ENTRY(Reset_Handler)`

```
ld.lld: warning: cannot find entry symbol _start; not setting start address
  Entry point address: 0x0                    ← ⚠
```

加上之后（同一份脚本、同样的 `.o`）：

```
  （无警告）
  Entry point address: 0x8000015              ← ✅
```

⚠ 这是六条里**唯一会说话的一条**，但只给 warning。
`.bin` 照样能用（芯片不看 ELF 头），所以很容易被忽略——
直到你用调试器下断点，发现断不到 `Reset_Handler`。

## 三、失败③：向量表不写 ISR → ISR 被 gc

`main.c` 里写了 `SysTick_Handler`，但向量表只有 4 项（没写第 15 项）：

```
08000010 T Default_Handler
08000014 T Reset_Handler
0800006c T main
→ SysTick_Handler 是否被 gc：已被删除         ← ❌
```

和 [19.3](../19-systick-and-timer/19.1~19.3-SysTick是内核自带的心跳-配置成1ms心跳-g_ms与回绕安全的时间比较.md#193-g_ms-与回绕安全的时间比较) 是同一个坑
（那里测得 text 124 → 52，差值 72 B = 向量表 56 B + ISR 16 B）。

✅ **对策**：向量表写全 16 项（至少把要用的 ISR 都写进去）。
⚠ `__attribute__((used))` **救不了**——它只保住代码，不保住"中断能进来"。

## 四、失败④：`Reset_Handler` 不搬 `.data` / 不清 `.bss`

```c
void Reset_Handler(void){ main(); for(;;){} }     /* ❌ 少了两步 */
```

实测：

```
链接：成功
   text    data     bss     dec     hex
     72      20       8     100      64
20000000 00000004 D g_init      ← 初值 0x1234 存在 Flash 的 _sidata 处
20000004 00000004 B g_zero
20000008 00000004 B g_out
```

**链接完全通过，符号表也完全正常。**
但上电后 `g_init` 读到的**不是 `0x1234`**，而是 RAM 的上电随机值；
`g_zero` 也**不是 0**。

⚠ **诚实标注**：本机无真机，**"读到随机值"是机制推导，不是我量出来的**。
实测到的是"链接成功、符号位置正确、没有任何告警"这一层。

✅ **对策**：`Reset_Handler` 里三步不能少（搬 `.data` → 清 `.bss` → `main()`）。

## 五、⚠ 实测推翻常识：漏 `-mthumb` / 漏 `-mcpu` 都没事

这两条我原本以为会报错，实测结果相反：

| 漏掉的 flag | 实测结果 |
|---|---|
| `-mthumb` | **编译通过**（exit 0），反汇编仍是 `b/movw/movt` 等 **Thumb 2 字节指令** |
| `-mcpu=cortex-m3` | **编译通过**（exit 0），无任何警告 |

```
漏 -mthumb 的反汇编（仍是 Thumb）：
       0: e7fe          b  0x0 <Default_Handler>   @ imm = #-0x4
       2: f240 0000     movw  r0, #0x0
       6: f240 0100     movw  r1, #0x0
```

原因：`--target=armv7m-none-eabi` **这个 triple 本身已经隐含 Thumb**
（ARMv7-M 架构只支持 Thumb 指令集，没有 ARM 状态）。

⚠ **但别因此就不写**：

1. 换成 `--target=armv7em-none-eabi`（M4F）或其他架构时，隐含假设会变；
2. 别人读你的 `Makefile` 时，**显式写出来是自文档**；
3. `-mcpu` 影响的是**指令调度与可用指令集**（如 M4 的 DSP 扩展），
   漏了会退化到通用默认，可能悄悄变慢——**这次实测没报错，不代表没代价**。

## 六、汇总对照表

| # | 做错 | 链接器说 | 实测数字 | 上电后 |
|---|---|---|---|---|
| ① | `.vectors` 漏 `KEEP` | 静默 | 226 → **206 B**，入口 `0x8000001` | SP = 指令值，一 `push` 就飞 |
| ② | 漏 `ENTRY` | **warning** | 入口 **0x0**（正常 `0x8000015`） | `.bin` 能用，调试器断不到 |
| ③ | 向量表不写 ISR | 静默 | ISR 符号消失（19.3：124→52） | 中断触发 → HardFault |
| ④ | 不搬 `.data`/不清 `.bss` | 静默 | 链接成功，符号正常 | 全局初值是 RAM 随机值 |
| ⑤ | 漏 `-mthumb` | 静默 | 编译通过，**仍是 Thumb**（triple 隐含） | ⚠ 本次无影响，但不代表通用 |
| ⑥ | 漏 `-mcpu` | 静默 | 编译通过 | 可能悄悄退化指令调度 |

## 坑点

| 坑 | 原书怎么说 | 实际是什么（实测） |
|---|---|---|
| "链接能过就说明配置对了" | —— | ❌ 实测 **6 种错误里 5 种静默通过** |
| "尺寸变小总是好事" | —— | ⚠ 实测漏 `KEEP` 时 **226 → 206 B**，其实是**向量表被删了** |
| "漏 `-mthumb` 会编出 ARM 指令" | —— | ❌ 实测 `armv7m-none-eabi` **隐含 Thumb**，漏了也没事（但别依赖） |
| "漏 `-mcpu` 会报错" | —— | ❌ 实测 **exit=0**，静默 |
| "加 `used` 能保住 ISR" | —— | ⚠ 只保住代码，**中断照样进不来**（要修向量表） |
| "链接器会提醒我漏了什么" | 附录给清单 | ❌ 实测只有漏 `ENTRY` 给了一条 **warning** |

## 衔接

- **上一篇**：[A.2 清单每步的实测数据](#a2-清单每步的实测数据)。
- **清单本体**：[A.1 项目创建清单](#a1-项目创建清单)。
- **最贵的那个坑**：[19.3](../19-systick-and-timer/19.1~19.3-SysTick是内核自带的心跳-配置成1ms心跳-g_ms与回绕安全的时间比较.md#193-g_ms-与回绕安全的时间比较)（ISR 被 gc）。
- **链接器展开**：[11 链接器](../11-linker/README.md)。
- **本仓库的自动化检查**：`01-stm32/labs/01-bare-metal` 的 `make check-lds` / `check-nokeep` / `check-vectors`。

## 代码自测

<details>
<summary>Q1：为什么"尺寸变小"反而要警惕？</summary>

因为**删掉有用的东西也会变小**，而链接器不会告诉你删的是什么。

实测三组数字：

| 情况 | 尺寸 | 性质 |
|---|---|---|
| 基线（正确） | 226 B | —— |
| 漏 `KEEP`（向量表被删） | **206 B** | ❌ 坏了 |
| `/DISCARD/` 掉 `.ARM.exidx`（有意为之） | **210 B** | ✅ 有意的取舍 |

**两次都是"变小"，一次是 bug、一次是优化。**

⚠ 而且 206 比 210 **还小**——如果只看"谁更小"，
坏掉的那个版本会赢。这就是为什么**尺寸不能单独当指标**。

**正确的做法**：尺寸变化时要**同时看符号表**：

```sh
llvm-size app.elf                          # 尺寸
llvm-nm app.elf | grep -E 'g_vectors|Handler'   # 关键符号还在吗
llvm-readelf -h app.elf | grep -i entry    # 入口对吗
```

三个都对得上，"变小"才是优化。

**引申**：本仓库的纪律是**每个数字都要有出处**（[18.1](../18-next-steps/18.1~18.5-学会写作-学会阅读-学会合作与创造性借鉴-有用的开源工具-永不停上学习.md#181-学会写作)）。
尺寸这种"单一数字"尤其危险——
它看起来精确、可比较，但**完全没有告诉你变的是什么**。
</details>

<details>
<summary>Q2：漏 KEEP 时，为什么入口变成了 0x8000001 而不是 0x0？</summary>

因为 `ENTRY(Reset_Handler)` **还在**，只是 `Reset_Handler` 的地挪了。

```
正确（有 KEEP）：
  0x08000000  .vectors   16 B   ← SP=0x20005000, Reset=0x08000015
  0x08000010  .text            ← Reset_Handler 在这里
  → ENTRY(Reset_Handler) = 0x08000014 | 1 = 0x8000015   ✅

漏 KEEP（向量表被删）：
  0x08000000  .text            ← Reset_Handler 被挤到了最开头
  → ENTRY(Reset_Handler) = 0x08000000 | 1 = 0x8000001   ⚠
```

**入口地址本身"看起来合法"**：奇数（Thumb 标志 ✅）、在 Flash 里 ✅。
所以它通过了所有"格式检查"——只有**语义**是错的：
`0x08000000` 应该是 **SP** 的位置，现在放了代码。

⚠ 这正是本篇的核心教训：**裸机上"格式对"和"语义对"是两回事**。

| 检查 | 漏 KEEP 的版本 | 结论 |
|---|---|---|
| 入口是奇数？ | ✅ `0x8000001` | 格式对 |
| 入口在 Flash？ | ✅ | 格式对 |
| `0x08000000` 处是 SP？ | ❌ 是代码 | **语义错** |
| 向量表存在？ | ❌ 被删了 | **语义错** |

✅ 所以校验脚本**不能只查入口**，必须查**向量表前两项的语义**
（见 [A.2](#a2-清单每步的实测数据) 第三节）。
</details>

<details>
<summary>Q3：这六条里哪条最危险？</summary>

**第 ① 条（漏 `KEEP`）和第 ③ 条（向量表不写 ISR）并列。**

判据三条：**多晚被发现 × 多难定位 × 后果多严重**。

| # | 何时暴露 | 定位难度 | 后果 |
|---|---|---|---|
| ① 漏 `KEEP` | **上电第一条指令** | 难（入口看起来合法） | 完全不启动 |
| ② 漏 `ENTRY` | 调试时（`.bin` 能跑） | **容易**（有 warning） | 只影响调试 |
| ③ 向量表不写 ISR | **中断第一次触发** | ⭐ 最难（间歇性） | HardFault，且可能跑一阵才崩 |
| ④ 不搬 `.data` | 用到全局变量时 | 中（值随机，不像 bug 像玄学） | 逻辑错误，不是崩溃 |
| ⑤ 漏 `-mthumb` | **不会暴露**（本次无影响） | —— | 无 |
| ⑥ 漏 `-mcpu` | 可能永远不暴露 | —— | 可能悄悄变慢 |

**③ 最阴险**：程序能正常跑起来、主循环正常、LED 正常闪，
直到某个中断第一次触发——**如果那个中断很罕见（比如 1 小时一次）**，
你会得到一个"偶尔死机"的设备，而且**没有任何线索指向 ISR**。

**① 最彻底**：直接不启动，但因为它暴露得早（上电就不动），
反而比 ③ 好定位——至少你知道"根本没跑起来"。

⚠ **共同点**：两者都是 **`--gc-sections` 删了不该删的东西**。
所以本篇给的唯一硬建议是：

> **每次链完，用 `llvm-nm` 确认 `g_vectors` 和所有 ISR 都还在。**
> 花 5 秒，能挡住最贵的两个坑。
</details>
