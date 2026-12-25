/* vector.c —— 用 C 结构体铺一张硬件向量表（libopencm3 风格）
 *
 * 对照视频里 libopencm3 的 cm3/vector.h：同一张表，这里手写一遍。
 * 四个要点：
 *   ① 第 0 项是数据（栈顶地址），不是函数 —— 类型上就把它和其他项区分开
 *   ② 硬件保留洞（异常号 7~10、13）必须用占位成员顶住，否则后面全部错位
 *   ③ 没实现的入口用 weak alias 兜底到 Default_Handler —— 等价于
 *      汇编版 startup.S 的 .weak + .thumb_set（01-bare-metal）
 *   ④ 整张表放进 .isr_vector 段，链接脚本用 KEEP 钉在 Flash 首地址
 */
#include <stdint.h>

/* ---- 链接脚本给的符号（定义见 linker.ld） ------------------------------
 * 这些是"地址即值"的绝对符号：&_estack 就是栈顶数值本身。
 * 和 libopencm3 的 extern unsigned _stack; 是同一个习惯用法。 */
extern uint32_t _estack;         /* 栈顶 = SRAM 末尾 */
extern uint32_t _sidata;         /* .data 初值在 Flash 里的位置（LMA） */
extern uint32_t _sdata, _edata;  /* .data 的运行区间（VMA） */
extern uint32_t _sbss, _ebss;    /* .bss 区间：启动时清零 */

/* ---- ISR 类型：void f(void)，和硬件约定一致 --------------------------- */
typedef void (*isr_t)(void);

int  main(void);                 /* freestanding 里 main 只是个普通函数 */
void Reset_Handler(void);
void Default_Handler(void);

/* ---- 弱别名：没单独实现的入口全部兜底到 Default_Handler -----------------
 * 等价于汇编版的 .weak NMI_Handler ; .thumb_set NMI_Handler, Default_Handler。
 * 将来任何 .c 里定义同名强符号，链接器自动换掉对应表项，不用回来改这里。
 */
__attribute__((weak, alias("Default_Handler"))) void NMI_Handler(void);
__attribute__((weak, alias("Default_Handler"))) void HardFault_Handler(void);
__attribute__((weak, alias("Default_Handler"))) void MemManage_Handler(void);
__attribute__((weak, alias("Default_Handler"))) void BusFault_Handler(void);
__attribute__((weak, alias("Default_Handler"))) void UsageFault_Handler(void);
__attribute__((weak, alias("Default_Handler"))) void SVC_Handler(void);
__attribute__((weak, alias("Default_Handler"))) void DebugMon_Handler(void);
__attribute__((weak, alias("Default_Handler"))) void PendSV_Handler(void);

/* SysTick_Handler 故意不兜底 —— main.c 里有真的实现（强符号）。
 * 表里直接填它，这正是 weak/strong 机制的演示。 */
void SysTick_Handler(void);

/* ---- 向量表本体 ---------------------------------------------------------
 * 视频里 vector_table_t 的手写版。字段顺序 = 异常号顺序，一个都不能错：
 * C 结构体没有洞，硬件有 —— reserved 成员就是用来对齐那些洞的。
 */
typedef struct {
    unsigned int *initial_sp_value;  /*  0    栈顶（数据！不是函数）   */
    isr_t reset;                     /*  1    Reset_Handler           */
    isr_t nmi;                       /*  2    NMI                     */
    isr_t hard_fault;                /*  3    HardFault               */
    isr_t memory_manage_fault;       /*  4    MemManage（M0 没有）     */
    isr_t bus_fault;                 /*  5    BusFault（M0 没有）      */
    isr_t usage_fault;               /*  6    UsageFault（M0 没有）    */
    isr_t reserved_x001c[4];         /*  7~10 硬件保留洞               */
    isr_t sv_call;                   /* 11    SVCall                  */
    isr_t debug_monitor;             /* 12    DebugMonitor（M0 没有）  */
    isr_t reserved_x0034;            /* 13    硬件保留洞               */
    isr_t pend_sv;                   /* 14    PendSV                  */
    isr_t systick;                   /* 15    SysTick                 */
    isr_t irq[8];                    /* 16+   外设中断，铺 8 个示意    */
} vector_table_t;

/* section 把它放进 .isr_vector（链接脚本 KEEP 钉在 Flash 首地址），
 * used 防止编译器觉得"没人引用"把它丢掉。 */
__attribute__((section(".isr_vector"), used))
const vector_table_t vector_table = {
    .initial_sp_value   = &_estack,
    .reset              = Reset_Handler,
    .nmi                = NMI_Handler,
    .hard_fault         = HardFault_Handler,
    .memory_manage_fault = MemManage_Handler,
    .bus_fault          = BusFault_Handler,
    .usage_fault        = UsageFault_Handler,
    .reserved_x001c     = { 0, 0, 0, 0 },
    .sv_call            = SVC_Handler,
    .debug_monitor      = DebugMon_Handler,
    .reserved_x0034     = 0,
    .pend_sv            = PendSV_Handler,
    .systick            = SysTick_Handler,   /* 强符号：main.c 的真 ISR */
    .irq                = { Default_Handler, Default_Handler,
                            Default_Handler, Default_Handler,
                            Default_Handler, Default_Handler,
                            Default_Handler, Default_Handler },
};

/* ---- Reset_Handler：上电后硬件装进 PC 的第一段代码 ----------------------
 * 干四件事里最实在的三件（第①件"铺表"在上面由链接器完成）：
 *   ② 搬 .data   ③ 清 .bss   ④ 进 main
 */
void Reset_Handler(void)
{
    /* ② .data：初值在 Flash（_sidata），运行地址在 RAM。
     * main.c 的 g_blink_period 必须靠这几行才有初值 500。 */
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }

    /* ③ .bss：漏了这几行，全局变量读到的是 SRAM 上电残留。
     * main.c 的 g_systick_count 必须靠这几行才从 0 开始数。 */
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0u;
    }

    /* ④ 裸机没有"退出"，main 不该返回。 */
    (void)main();
    for (;;) {
    }
}

/* ---- Default_Handler：所有没实现入口的兜底 ------------------------------
 * 裸机阶段"停下来"比"乱跑"好定位：挂调试器 halt 后 pc 停在这里，
 * 读 IPSR 就知道是几号异常闯进来的。
 */
void Default_Handler(void)
{
    for (;;) {
    }
}
