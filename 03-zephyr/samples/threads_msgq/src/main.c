/* threads_msgq —— 双线程 + k_msgq 的最小骨架
 *
 * 对应 FreeRTOS 版（02-freertos/labs/02-queue）的结构：
 *   “中断侧 put、任务侧 get” 在这里由 k_timer 扮演中断侧——
 *   timer handler 跑在 ISR 上下文（对照 FreeRTOS 的 xQueueSendFromISR），
 *   consumer 是正经线程（对照 xQueueReceive 阻塞）。
 *
 * 结构刻意和 FreeRTOS 版一一对照，方便两版做行数 / .text 对账（lab 验收项）。
 */
#include <zephyr/kernel.h>

#define MSGQ_SIZE 16u

/* 消息队列：项 = uint32_t，16 项，4 字节对齐。
 * K_MSGQ_DEFINE 是静态分配（对照 FreeRTOS 的 StaticQueue）——
 * 内存占多少链接时就钉死，这一点两版一致。 */
K_MSGQ_DEFINE(msgq, sizeof(uint32_t), MSGQ_SIZE, 4);

static volatile uint32_t g_overflow;   /* put 失败计数：队列满时 ISR 侧不能等 */

/* 中断侧：k_timer 的 handler 在 ISR 上下文执行 */
static void producer_isr(struct k_timer *timer)
{
	ARG_UNUSED(timer);
	static uint32_t n;
	int rc = k_msgq_put(&msgq, &n, K_NO_WAIT);   /* ISR 里绝不能 K_FOREVER */
	if (rc != 0) {
		g_overflow++;                          /* 满了就记一笔（可观测性） */
	} else {
		n++;
	}
}

K_TIMER_DEFINE(producer, producer_isr, NULL);

/* 任务侧：阻塞等消息，拿到就打印 */
static void consumer_main(void *p0, void *p1, void *p2)
{
	ARG_UNUSED(p0); ARG_UNUSED(p1); ARG_UNUSED(p2);
	uint32_t v;
	for (;;) {
		k_msgq_get(&msgq, &v, K_FOREVER);      /* 对照 xQueueReceive(..., portMAX_DELAY) */
		printk("consumer: got %u (overflow=%u)\n", v, g_overflow);
	}
}

/* 注意：本 Zephyr 版本的 K_THREAD_DEFINE 第 9 参是“毫秒整数”（内部走
 * Z_THREAD_INIT_DELAY_INITIALIZER → SYS_TIMEOUT_MS），不是 k_timeout_t——
 * 传 K_NO_WAIT 会编不过（time_units.h 里 k_timeout_t == int 操作数错误）。 */
K_THREAD_DEFINE(consumer, 1024, consumer_main, NULL, NULL, NULL,
		K_PRIO_PREEMPT(1), 0, 0);

int main(void)
{
	printk("threads_msgq: timer(100ms) -> isr put -> msgq -> consumer\n");
	k_timer_start(&producer, K_MSEC(100), K_MSEC(100));
	return 0;   /* main 线程退出无碍：consumer 是独立线程 */
}
