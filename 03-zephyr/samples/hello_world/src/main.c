/* hello_world —— Zephyr 最小应用
 *
 * Zephyr 里 main() 本身就是一个线程（03-zephyr/04 多线程篇的入口论点），
 * printk 走 Zephyr 的日志后端（UART），不需要自己初始化串口——
 * 这正是“工程化第二遍”和 02-freertos/labs/01 手搭一切的第一个体感差异。
 */
#include <zephyr/kernel.h>

int main(void)
{
	printk("Hello World from %s\n", CONFIG_BOARD);
	return 0;
}
