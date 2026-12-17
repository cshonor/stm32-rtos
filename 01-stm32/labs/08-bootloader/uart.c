/* uart.c —— 见 uart.h。HSI 8MHz，USART1 挂 APB2，115200 8N1。
 * 初始化顺序照抄 10.5 的装配清单：时钟 → 引脚复用 → BRR → CR1。 */
#include "uart.h"

#define RCC_APB2ENR (*(volatile uint32_t *)0x40021018u)
#define GPIOA_CRH   (*(volatile uint32_t *)0x40010804u)
#define USART1_SR   (*(volatile uint32_t *)0x40013800u)
#define USART1_DR   (*(volatile uint32_t *)0x40013804u)
#define USART1_BRR  (*(volatile uint32_t *)0x40013808u)
#define USART1_CR1  (*(volatile uint32_t *)0x4001380cu)

#define TXE         (1u << 7)
#define UART_BRR_VAL ((8000000u + 115200u / 2u) / 115200u)   /* = 69 */

void uart1_init(void)
{
    RCC_APB2ENR |= (1u << 2) | (1u << 14);
    GPIOA_CRH &= ~(0xFu << 4); GPIOA_CRH |= (0xBu << 4);      /* PA9 = AF 推挽 */
    USART1_BRR = UART_BRR_VAL;
    USART1_CR1 = (1u << 13) | (1u << 3);                      /* UE + TE */
}

void uart1_putc(char c)
{
    while ((USART1_SR & TXE) == 0u) { }
    USART1_DR = (uint32_t)(uint8_t)c;
}

void uart1_puts(const char *s)
{
    while (*s) uart1_putc(*s++);
}

void uart1_put_u32(uint32_t v)
{
    char buf[11];
    int i = 0;
    if (v == 0u) { uart1_putc('0'); return; }
    while (v > 0u) { buf[i++] = (char)('0' + (v % 10u)); v /= 10u; }
    while (i > 0) uart1_putc(buf[--i]);
}

void uart1_put_hex32(uint32_t v)
{
    static const char d[] = "0123456789abcdef";
    for (int s = 28; s >= 0; s -= 4) uart1_putc(d[(v >> s) & 0xFu]);
}
