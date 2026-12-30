/*
 * FreeRTOS V202411.00 (Kernel V11.1.0)
 * STM32G431RBTx (Cortex-M4F) - Keil MDK / ARMCC
 *
 * Clock: HSE 24 MHz, PLLM = 3, PLLN = 20, PLLR = 2  ->  SYSCLK = 80 MHz
 * (matches SystemClock_Config() in Core/Src/main.c and 4Ttest_01.ioc)
 */

#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

/* SystemCoreClock is updated by HAL_RCC_ClockConfig(); it is declared in
 * system_stm32g4xx.h.  Declared here so this header stays self-contained when
 * included by the FreeRTOS port file. */
#include <stdint.h>
extern uint32_t SystemCoreClock;

/*-----------------------------------------------------------
 * Application specific definitions.
 *----------------------------------------------------------*/
#define configUSE_PREEMPTION                    1//是否开启抢占式调度
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 0
#define configUSE_TICKLESS_IDLE                 0
#define configCPU_CLOCK_HZ                      ( SystemCoreClock )
#define configTICK_RATE_HZ                      ( ( TickType_t ) 1000 )//tick的频率，1ms一次tick中断
#define configMAX_PRIORITIES                    ( 5 )//最大任务优先级
#define configMINIMAL_STACK_SIZE                ( ( unsigned short ) 128 )//最小任务栈大小
#define configTOTAL_HEAP_SIZE                   ( ( size_t ) ( 12 * 1024 ) )//C语言堆空间
#define configMAX_TASK_NAME_LEN                 ( 16 )//最大任务名长度
#define configUSE_16_BIT_TICKS                  0
#define configIDLE_SHOULD_YIELD                 1
#define configUSE_MUTEXES                       1
#define configUSE_RECURSIVE_MUTEXES             0
#define configUSE_COUNTING_SEMAPHORES           0
#define configQUEUE_REGISTRY_SIZE               0
#define configUSE_TRACE_FACILITY                0
#define configUSE_STATS_FORMATTING_FUNCTIONS    0
#define configUSE_TIMERS                        0
#define configTIMER_TASK_PRIORITY               ( 2 )
#define configTIMER_QUEUE_LENGTH                10
#define configTIMER_TASK_STACK_DEPTH            ( configMINIMAL_STACK_SIZE * 2 )

/* Hooks: keep disabled until the hook functions are implemented in the app. */
#define configUSE_IDLE_HOOK                     0
#define configUSE_TICK_HOOK                     0
#define configCHECK_FOR_STACK_OVERFLOW          0
#define configUSE_MALLOC_FAILED_HOOK            0
#define configGENERATE_RUN_TIME_STATS           0

/* Co-routine definitions (unused). */
#define configUSE_CO_ROUTINES                   0
#define configMAX_CO_ROUTINE_PRIORITIES         ( 2 )

/* API inclusion. */
#define INCLUDE_vTaskPrioritySet                1
#define INCLUDE_uxTaskPriorityGet               1
#define INCLUDE_vTaskDelete                     1
#define INCLUDE_vTaskCleanUpResources           0
#define INCLUDE_vTaskSuspend                    1
#define INCLUDE_vTaskDelayUntil                 1
#define INCLUDE_vTaskDelay                      1
#define INCLUDE_xTaskGetSchedulerState          1

/* Cortex-M specific definitions.
 * STM32G431 implements 4 bits of NVIC priority (16 levels). */
#ifdef __NVIC_PRIO_BITS
    #define configPRIO_BITS                     __NVIC_PRIO_BITS
#else
    #define configPRIO_BITS                     4
#endif

#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY        15
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY   5

#define configKERNEL_INTERRUPT_PRIORITY         ( configLIBRARY_LOWEST_INTERRUPT_PRIORITY << ( 8 - configPRIO_BITS ) )
#define configMAX_SYSCALL_INTERRUPT_PRIORITY    ( configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << ( 8 - configPRIO_BITS ) )

/* assert() semantics without depending on assert.h. */
#define configASSERT( x )    if( ( x ) == 0 ) { taskDISABLE_INTERRUPTS(); for( ;; ); }

/* Map the FreeRTOS port handlers onto the CMSIS vector table names.
 * NOTE: SVC_Handler / PendSV_Handler / SysTick_Handler must NOT also be defined
 * in Core/Src/stm32g4xx_it.c, otherwise the linker reports duplicate symbols.
 * Delete the empty implementations there so the port.c handlers are linked in. */

#define vPortSVCHandler             SVC_Handler
#define xPortPendSVHandler          PendSV_Handler
#define xPortSysTickHandler         SysTick_Handler

#endif /* FREERTOS_CONFIG_H */
