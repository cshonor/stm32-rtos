/* uart.c —— 见 uart.h。寄存器地址与初始化顺序照抄 10.5 的“装配清单”：
 * ① 外设时钟 → ② 引脚复用 → ③ BRR → ④ CR1(UE+TE) —— 顺序不能换。
 */
#include "uart.h"

#define RCC_APB2ENR (*(volatile uint32_t *)0x40021018u)
#define GPIOA_CRH   (*(volatile uint32_t *)0x40010804u)
#define USART1_SR   (*(volatile uint32_t *)0x40013800u)
#define USART1_DR   (*(volatile uint32_t *)0x40013804u)
#define USART1_BRR  (*(volatile uint32_t *)0x40013808u)
#define USART1_CR1  (*(volatile uint32_t *)0x4001380cu)

#define TXE         (1u << 7)

#define PCLK2_HZ    8000000u                  /* HSI 不分频，USART1 挂在 APB2 */
#define UART_BAUD   115200u
#define UART_BRR_VAL ((PCLK2_HZ + UART_BAUD / 2u) / UART_BAUD)   /* = 69，编译期常量 */

void uart1_init(void)
{
    RCC_APB2ENR |= (1u << 2) | (1u << 14);                /* ① GPIOA + USART1 时钟 */
    GPIOA_CRH &= ~(0xFu << 4); GPIOA_CRH |= (0xBu << 4);  /* ② PA9 = 复用推挽输出 */
    USART1_BRR = UART_BRR_VAL;                            /* ③ 波特率 115200 */
    USART1_CR1 = (1u << 13) | (1u << 3);                  /* ④ UE + TE（只发不收） */
}

void uart1_putc(char c)
{
    while ((USART1_SR & TXE) == 0u) { }                   /* 等发送数据寄存器空 */
    USART1_DR = (uint32_t)(uint8_t)c;
}

void uart1_puts(const char *s)
{
    while (*s) uart1_putc(*s++);
}

void uart1_put_u32(uint32_t v)
{
    char buf[11];                 /* 2^32-1 = 4294967295，10 位 + '\0' */
    int i = 0;
    if (v == 0u) { uart1_putc('0'); return; }
    while (v > 0u) { buf[i++] = (char)('0' + (v % 10u)); v /= 10u; }
    while (i > 0) uart1_putc(buf[--i]);
}
