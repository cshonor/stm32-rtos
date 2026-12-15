/* FreeRTOSConfig.h —— 02-freertos/labs/01-hello-task
 *
 * 全书配置只此一个文件（书 ch1 的 FreeRTOSConfig 逐项过一遍在此落地）。
 * 板子：NUCLEO-F103RB（Cortex-M3，复位后 HSI 8MHz，先不配 PLL——
 *       时钟树是 01-stm32/21 的事，本实验不欠它的债）。
 *
 * RAM 预算纪律（labs/README.md）：20K 是硬约束。
 *   heap 先给 8K；configASSERT + 栈检查方法二从第一个实验就开。
 */

#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

/* ---------------- 与板子相关的硬参数 ---------------- */

#define configCPU_CLOCK_HZ                      ( ( unsigned long ) 8000000 )   /* HSI 8MHz */
#define configTICK_RATE_HZ                      ( ( TickType_t ) 1000 )         /* 1ms 一拍 */
#define configTOTAL_HEAP_SIZE                   ( ( size_t ) ( 8 * 1024 ) )     /* 20K 里先给 8K */
#define configMINIMAL_STACK_SIZE                ( ( unsigned short ) 128 )      /* idle 任务栈（字） */

/* ---------------- 调度器 ---------------- */

#define configUSE_PREEMPTION                    1
#define configUSE_TIME_SLICING                  1
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 0
#define configMAX_PRIORITIES                    5
#define configUSE_16_BIT_TICKS                  0
#define configIDLE_SHOULD_YIELD                 1
#define configTICKLESS_IDLE                     0                       /* ch10 再开 */

/* ---------------- 内核特性开关（02–04 实验要用，先开好） ---------------- */

#define configUSE_MUTEXES                       1
#define configUSE_BINARY_SEMAPHORES             1
#define configUSE_COUNTING_SEMAPHORES           1
#define configUSE_RECURSIVE_MUTEXES             1
#define configUSE_TASK_NOTIFICATIONS            1
#define configUSE_QUEUE_SETS                    0
#define configUSE_TIMERS                        0                       /* timer 任务吃栈，本实验不开 */
#define configSUPPORT_DYNAMIC_ALLOCATION        1
#define configSUPPORT_STATIC_ALLOCATION         0

/* ---------------- 钩子：不用就 0，别留空函数 ---------------- */

#define configUSE_IDLE_HOOK                     0
#define configUSE_TICK_HOOK                     0
#define configUSE_MALLOC_FAILED_HOOK            1
#define configCHECK_FOR_STACK_OVERFLOW          2                       /* 书 11.2 方法二，从 day1 开 */

/* ---------------- 中断优先级（Cortex-M3：数值越大优先级越低） ----------------
 * 内核自己的 tick/PendSV 占最低档；任何要调 ...FromISR() 的 ISR
 * 优先级必须 ≥ configMAX_SYSCALL_INTERRUPT_PRIORITY（数值上不大于它）。
 * 设错的典型死法：高优先级 ISR 调 API → HardFault（labs/README 坑点第一条）。 */
#define configKERNEL_INTERRUPT_PRIORITY         255                     /* 0b11111111 */
#define configMAX_SYSCALL_INTERRUPT_PRIORITY    191                     /* 0b10111111 */

/* ---------------- handler 改名：把 port 层实现“塞回”向量表 ----------------
 * 启动文件 startup.S 把 SVC/PendSV/SysTick 做成弱别名到 Default_Handler；
 * 这里让 port.c 生成的函数名正好等于向量名，强定义自然覆盖弱别名——
 * 向量表一行不改，这就是本实验 README 说的“第一个坑”的解法。 */
#define vPortSVCHandler                         SVC_Handler
#define xPortPendSVHandler                      PendSV_Handler
#define xPortSysTickHandler                     SysTick_Handler

/* ---------------- 断言 / 错误钩子 ----------------
 * 裸机上没有 stderr：assert 失败 = 关中断死循环，剩下的交给调试器。 */
#define configASSERT( x )  do { if ( ( x ) == 0 ) { taskDISABLE_INTERRUPTS(); for ( ;; ); } } while ( 0 )

/* ---------------- API 裁剪开关（V11 默认 0：不开 = 链接报 undefined symbol） ---------------- */

#define INCLUDE_vTaskDelay              1
#define INCLUDE_xTaskDelayUntil         1
#define INCLUDE_xTaskGetTickCount       1
#define INCLUDE_vTaskDelete             1
#define INCLUDE_xTaskGetIdleTaskHandle  1   /* 书 11.3 水位观测要用 */

#endif /* FREERTOS_CONFIG_H */
