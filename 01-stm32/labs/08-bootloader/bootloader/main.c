/* main.c —— 08-bootloader/bootloader：上电第一段固件，干完三件事就跳 App
 *
 * 对应笔记：
 *   - hardware/README.md §6.15（Bootloader 三件事：初始化 / 判断 / 跳转）
 *   - 01-stm32/11-linker/11.6（跳转的三件事：VTOR / 关中断 / MSP）
 *   - README 顶层「面试备战」题④（OTA：标志位最后写——本骨架里的 magic 就是那个标志的雏形）
 *
 * 流程：初始化 → 亮灯 3 次慢闪（肉眼确认“现在是 BL”）→ 写 .noinit 魔数 →
 *       串口报告 → jump_to_app()。烧录顺序：先烧 App（0x08004000），再烧 BL（0x08000000）。
 */
#include <stdint.h>
#include "uart.h"

/* 与 boards/f103rb.mk 的 Flash 布局约定：BL 占前 16K，App 从 0x08004000 起。
 * 两边必须一致：BL 的跳转地址 = App 链接脚本的 ORIGIN。 */
#define APP_ADDR    0x08004000u
#define SCB_VTOR    (*(volatile uint32_t *)0xE000ED08u)   /* SCB->VTOR（CM3 私有外设区） */

#define RCC_APB2ENR (*(volatile uint32_t *)0x40021018u)
#define GPIOA_CRL   (*(volatile uint32_t *)0x40010800u)
#define GPIOA_BSRR  (*(volatile uint32_t *)0x40010810u)
#define LED_PIN     5u

/* .noinit：启动代码不清零，烧完用 openocd 读回可证明“真的跑到过这一行”
 * boot_stage 是 startup.S（复制自 03-gpio-blink）Reset_Handler 写的面包屑，必须提供。 */
__attribute__((section(".noinit"))) volatile uint32_t boot_stage;
__attribute__((section(".noinit"))) volatile uint32_t bl_magic;

static void board_init(void)
{
    RCC_APB2ENR |= (1u << 2);
    GPIOA_CRL &= ~(0xFu << (LED_PIN * 4u));
    GPIOA_CRL |=  (0x2u << (LED_PIN * 4u));
}

/* 教学用忙等（HSI 8MHz 下约 ms 毫秒），工程版见 06-timer（SysTick） */
static void delay_ms(volatile uint32_t ms)
{
    while (ms--) { for (volatile uint32_t i = 0; i < 2000u; i++) { } }
}

/* 跳转的三件事（11.6）：关中断 → VTOR 重定位 → 换 MSP → 跳。
 * 漏 VTOR 是最常见的坑：程序能跑，但中断全进错向量表。 */
static void jump_to_app(void)
{
    uint32_t msp = *(volatile uint32_t *)APP_ADDR;           /* App 向量表第 0 字 = 栈顶 */
    uint32_t pc  = *(volatile uint32_t *)(APP_ADDR + 4u);    /* 第 1 字 = App Reset_Handler */

    __asm volatile ("cpsid i" ::: "memory");                 /* ① 关中断 */
    SCB_VTOR = APP_ADDR;                                     /* ② 向量表重定位 */
    __asm volatile ("msr msp, %0" :: "r" (msp) : "memory");  /* ③ 换主栈 */
    ((void (*)(void))pc)();                                  /* ④ 跳（bit0=1，Thumb 态） */
    for (;;) { }                                             /* 到不了这里 */
}

int main(void)
{
    board_init();
    uart1_init();
    uart1_puts("[BL] alive @0x08000000\n");

    for (int i = 0; i < 3; i++) {                            /* 慢闪 ×3 = “我是 BL” */
        GPIOA_BSRR = (1u << LED_PIN);
        delay_ms(300);
        GPIOA_BSRR = (1u << (LED_PIN + 16u));
        delay_ms(300);
    }

    bl_magic = 0xB1B1B1B1u;                                  /* 升级判定/跳转标志的雏形（题④） */
    uart1_puts("[BL] jump -> 0x08004000\n");

    jump_to_app();
    return 0;
}
