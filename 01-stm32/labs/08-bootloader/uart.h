/* uart.h —— 08-bootloader 两个镜像共享的 USART1 轮询发送（身份输出用）
 * 素材：01-stm32/10-interrupts/10.5-完整程序.md（只取发送路径）。
 */
#ifndef LAB08_UART_H
#define LAB08_UART_H

#include <stdint.h>

void uart1_init(void);
void uart1_putc(char c);
void uart1_puts(const char *s);
void uart1_put_u32(uint32_t v);
void uart1_put_hex32(uint32_t v);   /* 8 位十六进制，打印地址/魔数用 */

#endif
