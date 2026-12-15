/* main.c —— 01-hello-task：两个任务，亲眼看到调度器
 *
 * 对应笔记：01-stm32/20-towards-freertos（20.1 任务与调度的硬件落点）。
 * 两个任务各干各的，谁也不用管谁——这正是 RTOS 要买的东西：
 *   task_led  每 500ms 翻转一次 PA5（LD2）
 *   task_uart 每 1s 从串口打一行计数（vTaskDelayUntil：周期不被处理时间漂移）
 *
 * 验收时对照看（labs/README.md）：
 *   - 串口两任务输出交错、周期稳定 → 调度器真的在切
 *   - gdb `break xPortPendSVHandler` → PendSV 前后 pxCurrentTCB 指向不同任务
 *   - `make size` 出的 RAM 账 ≤ 20K
 */
#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"
#include "uart.h"

/* NUCLEO-F103RB：LD2 = PA5（高电平点亮），见 01-stm32/03-gpio-blink */
#define RCC_APB2ENR (*(volatile uint32_t *)0x40021018u)
#define GPIOA_CRL   (*(volatile uint32_t *)0x40010800u)
#define GPIOA_BSRR  (*(volatile uint32_t *)0x40010810u)
#define LED_PIN     5u

/* startup.S 的 Reset_Handler 会写这个面包屑（继承自 03-gpio-blink 的启动文件）。
 * 放 .noinit：启动代码不清零，烧完用 openocd 读回能证明“真的跑过 Reset_Handler”。 */
__attribute__((section(".noinit"))) volatile uint32_t boot_stage;

static void board_init(void)
{
    RCC_APB2ENR |= (1u << 2);                          /* GPIOA 时钟（永远是第一件事） */
    GPIOA_CRL &= ~(0xFu << (LED_PIN * 4u));            /* PA5 清 4 位 */
    GPIOA_CRL |=  (0x2u << (LED_PIN * 4u));            /* 通用推挽输出 2MHz */
}

static void task_led(void *arg)
{
    (void)arg;
    for (;;) {
        GPIOA_BSRR = (1u << LED_PIN);                  /* 亮 */
        vTaskDelay(pdMS_TO_TICKS(250));
        GPIOA_BSRR = (1u << (LED_PIN + 16u));          /* 灭（BSRR 高 16 位 = 复位） */
        vTaskDelay(pdMS_TO_TICKS(250));
    }
}

static void task_uart(void *arg)
{
    (void)arg;
    TickType_t last = xTaskGetTickCount();
    uint32_t n = 0;
    for (;;) {
        uart1_puts("[task_uart] n=");
        uart1_put_u32(n++);
        uart1_puts(" tick=");
        uart1_put_u32((uint32_t)xTaskGetTickCount());
        uart1_putc('\n');
        vTaskDelayUntil(&last, pdMS_TO_TICKS(1000));   /* 绝对周期：累计误差 = 0 */
    }
}

/* configCHECK_FOR_STACK_OVERFLOW=2 / configUSE_MALLOC_FAILED_HOOK 要求的钩子。
 * 裸机没有 stderr：出事先关中断停住，剩下的交给 gdb（`make gdb`）。 */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void)xTask; (void)pcTaskName;
    taskDISABLE_INTERRUPTS();
    for (;;) { }
}

void vApplicationMallocFailedHook(void)
{
    taskDISABLE_INTERRUPTS();
    for (;;) { }
}

int main(void)
{
    board_init();
    uart1_init();
    uart1_puts("boot: freertos 01-hello-task\n");

    xTaskCreate(task_led,  "led",  configMINIMAL_STACK_SIZE, NULL, 1, NULL);
    xTaskCreate(task_uart, "uart", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
    vTaskStartScheduler();          /* 这行之后 main 不再返回 */

    for (;;) { }                    /* 到不了这里：真到了说明 heap/配置有问题 */
    return 0;
}
