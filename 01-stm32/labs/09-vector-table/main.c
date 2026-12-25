/* main.c —— 验证这张 C 结构体表真的被硬件用了
 *
 * SysTick 每 1ms 打断 main 一次：硬件自动查表第 15 项、跳 SysTick_Handler。
 * 表如果是错的（比如 systick 那一格填歪了），计数器永远是 0、LED 永远不闪
 * —— 不需要猜，一个变量就能判死刑。
 */
#include <stdint.h>

/* ---- SysTick（内核外设，PPB 区；见 19.1 笔记） -------------------------
 * CTRL: bit0 ENABLE | bit1 TICKINT（溢出挂起异常）| bit2 CLKSOURCE(1=AHB) */
#define STK_CTRL  (*(volatile uint32_t *)0xE000E010u)
#define STK_LOAD  (*(volatile uint32_t *)0xE000E014u)
#define STK_VAL   (*(volatile uint32_t *)0xE000E018u)

/* ---- F103 默认时钟：HSI 8MHz（没动时钟树） ----------------------------- */
#define AHB_HZ   8000000u
#define TICK_HZ  1000u                        /* 1ms 一次 */
#define RELOAD   (AHB_HZ / TICK_HZ - 1u)      /* 7999：含 0 共 8000 拍 */

/* ---- LED：NUCLEO-F103RB 的 LD2 = PA5 ----------------------------------- */
#define RCC_APB2ENR (*(volatile uint32_t *)0x40021018u)
#define GPIOA_CRL   (*(volatile uint32_t *)0x40010800u)
#define GPIOA_ODR   (*(volatile uint32_t *)0x4001080Cu)

/* 这两个变量是 Reset_Handler 干活的证据：
 *   g_systick_count 住 .bss —— 必须被清零，否则从 SRAM 残留值开始数；
 *   g_blink_period  住 .data —— 必须被搬运，否则读不到 500。
 * 表（vector.c）+ 启动（Reset_Handler）+ 这里，三环互相作证。 */
volatile uint32_t g_systick_count;        /* .bss */
volatile uint32_t g_blink_period = 500;   /* .data */

/* 真 ISR：表里第 15 项填的就是它（强符号）。
 * 名字必须和向量表里用的一致 —— 错一个字母，硬件就跳去 Default_Handler
 * （ch03 实测过：向量表漏写的 ISR 会被链接器当垃圾 gc 掉，静默不触发）。 */
void SysTick_Handler(void)
{
    g_systick_count++;
}

int main(void)
{
    uint32_t last = 0;

    RCC_APB2ENR |= (1u << 2);      /* IOPAEN：开 GPIOA 时钟（|= 的原因见翻车点#7） */
    GPIOA_CRL   |= (0x2u << 20);   /* PA5：推挽输出 2MHz（MODE=10，F1 是 CRL 不是 MODER） */

    /* SysTick 三件套（对应视频里 libopencm3 的封装）：
     *   systick_set_frequency → STK_LOAD
     *   counter_enable        → STK_CTRL bit0
     *   interrupt_enable      → STK_CTRL bit1                                */
    STK_LOAD = RELOAD;
    STK_VAL  = 0;
    STK_CTRL = (1u << 2) | (1u << 1) | (1u << 0);   /* AHB | TICKINT | ENABLE */

#if 0
    /* 打开再烧录 = 故意踩坑演示：写非法地址触发 HardFault。
     * 本例没实现 HardFault_Handler → 落进 weak alias 的 Default_Handler。
     * `make probe` 会看到 pc 停在 Default_Handler、IPSR = 3。 */
    *(volatile uint32_t *)0xFFFFFFFFu = 0;
#endif

    for (;;) {
        uint32_t now = g_systick_count;
        if (now - last >= g_blink_period) {   /* 无符号减法：回绕安全（19.1） */
            last = now;
            GPIOA_ODR ^= (1u << 5);           /* 翻转 LED（读-改-写只在这发生） */
        }
    }
}
