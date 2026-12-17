/* main.c —— 08-bootloader/app：被 Bootloader 跳转的业务固件
 *
 * 与 03-gpio-blink 的差别只有两处，但这两处就是“当 App”的全部代价：
 *   1. 链接脚本 ORIGIN = 0x08004000（vector 表不在 Flash 首地址，靠 BL 设 VTOR）
 *   2. 上电时 MSP/PC 由 BL 从本镜像向量表读入，不是自己站在 0x08000000
 *
 * 验收证据：串口先打 [BL] 再打 [APP]、bl_magic 非 0（证明从 BL 跳过来）、
 *          LED 从慢闪（BL）变快闪（本镜像）。
 */
#include <stdint.h>
#include "uart.h"

#define RCC_APB2ENR (*(volatile uint32_t *)0x40021018u)
#define GPIOA_CRL   (*(volatile uint32_t *)0x40010800u)
#define GPIOA_BSRR  (*(volatile uint32_t *)0x40010810u)
#define LED_PIN     5u

/* 与 bootloader/main.c 里写的是同一个 .noinit 段——RAM 地址由链接脚本排布决定，
 * 两个镜像各自链接，地址可能不同！验收时以 `make symbols | grep magic` 为准。
 * boot_stage 是 startup.S（复制自 03-gpio-blink）Reset_Handler 写的面包屑，必须提供。 */
__attribute__((section(".noinit"))) volatile uint32_t boot_stage;
__attribute__((section(".noinit"))) volatile uint32_t bl_magic;   /* BL 写入，本镜像只读 */
__attribute__((section(".noinit"))) volatile uint32_t app_magic;

static void board_init(void)
{
    RCC_APB2ENR |= (1u << 2);
    GPIOA_CRL &= ~(0xFu << (LED_PIN * 4u));
    GPIOA_CRL |=  (0x2u << (LED_PIN * 4u));
}

static void delay_ms(volatile uint32_t ms)
{
    while (ms--) { for (volatile uint32_t i = 0; i < 2000u; i++) { } }
}

int main(void)
{
    board_init();
    uart1_init();

    uart1_puts("[APP] alive @0x08004000\n");
    uart1_puts("[APP] bl_magic=0x");
    uart1_put_hex32(bl_magic);            /* 非 0xB1B1B1B1 说明不是从 BL 跳来的 */
    uart1_putc('\n');

    app_magic = 0xA0A0A0A0u;

    for (;;) {                            /* 快闪 = “我是 App”（BL 是慢闪） */
        GPIOA_BSRR = (1u << LED_PIN);
        delay_ms(100);
        GPIOA_BSRR = (1u << (LED_PIN + 16u));
        delay_ms(100);
    }
    return 0;
}
