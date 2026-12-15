/* uart.h —— USART1 轮询发送的最小封装
 *
 * 素材来自 01-stm32/10-interrupts/10.5-完整程序.md（那版带 RX 中断 + 环形缓冲，
 * 本实验只要“能打日志”，所以只保留轮询发送路径）。
 * 接线：NUCLEO-F103RB 的 PA9(TX) → USB 串口，115200 8N1。
 */
#ifndef LAB_UART_H
#define LAB_UART_H

#include <stdint.h>

void uart1_init(void);
void uart1_putc(char c);
void uart1_puts(const char *s);
void uart1_put_u32(uint32_t v);   /* 无 printf 环境下的十进制输出 */

#endif /* LAB_UART_H */
