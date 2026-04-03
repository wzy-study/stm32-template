#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

/*-----------------------------------------------------------
 * 应用特定的配置
 *----------------------------------------------------------*/

// 包含芯片特定的头文件


/*-----------------------------------------------------------
 * 基础配置
 *----------------------------------------------------------*/
#define configUSE_PREEMPTION                    1   // 1: 抢占式调度, 0: 协作式
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 0
#define configUSE_TICKLESS_IDLE                 0   // 1: 启用 tickless 低功耗
#define configCPU_CLOCK_HZ                      (168000000)  // 168MHz for STM32F407
#define configTICK_RATE_HZ                      (1000)             // 1ms tick
#define configMAX_PRIORITIES                    (7)                // 优先级数
#define configMINIMAL_STACK_SIZE                (128)              // 最小任务栈大小
#define configTOTAL_HEAP_SIZE                   ((size_t)(20 * 1024))  // FreeRTOS堆总大小20KB
#define configMAX_TASK_NAME_LEN                 (16)                //任务名最大长度
#define configUSE_16_BIT_TICKS                  0
#define configIDLE_SHOULD_YIELD                 1                   //空闲任务是否让步
#define configUSE_TASK_NOTIFICATIONS            1                   //任务通知功能
#define configUSE_MUTEXES                       1                   //互斥锁
#define configUSE_RECURSIVE_MUTEXES             1                   //传递互斥锁
#define configUSE_COUNTING_SEMAPHORES           1                   //计数信号量，用于资源计数
#define configUSE_QUEUE_SETS                    0                   //队列集。监听多个队列
#define configUSE_TIME_SLICING                  1                  // 时间片轮转
#define configUSE_NEWLIB_REENTRANT              0
#define configENABLE_BACKWARD_COMPATIBILITY     0
#define configNUM_THREAD_LOCAL_STORAGE_POINTERS 5

/* 内存分配配置 */
#define configSUPPORT_STATIC_ALLOCATION         0   // 不使用静态分配
#define configSUPPORT_DYNAMIC_ALLOCATION        1   // 使用动态分配
#define configAPPLICATION_ALLOCATED_HEAP        0   // 应用提供堆。0=FreeRTOS 自己管理堆

/* 钩子函数配置 */
#define configUSE_IDLE_HOOK                     0   //空闲任务钩子。空闲时执行的函数
#define configUSE_TICK_HOOK                     0   //时钟节拍钩子。每个 tick 执行的函数
#define configCHECK_FOR_STACK_OVERFLOW          0   // 栈溢出检测方法 (0,1,2)
#define configUSE_MALLOC_FAILED_HOOK            0   //内存分配失败钩子。malloc失败时调用
#define configUSE_DAEMON_TASK_STARTUP_HOOK      0

/* 运行统计和追踪 */
#define configGENERATE_RUN_TIME_STATS           0   //生成运行时统计（需要额外定时器）
#define configUSE_TRACE_FACILITY                1   //追踪工具。为调试器提供任务信息
#define configUSE_STATS_FORMATTING_FUNCTIONS    0   //统计格式化函数（通常不需要）

/* 协程配置 */
#define configUSE_CO_ROUTINES                   0
#define configMAX_CO_ROUTINE_PRIORITIES         (2)

/* 软件定时器配置 */
#define configUSE_TIMERS                        1   //启用软件定时器功能
#define configTIMER_TASK_PRIORITY               (configMAX_PRIORITIES - 1)  //定时器服务任务优先级（configMAX_PRIORITIES-1）
#define configTIMER_QUEUE_LENGTH                10  //定时器命令队列长度
#define configTIMER_TASK_STACK_DEPTH            (configMINIMAL_STACK_SIZE * 2)//定时器任务栈深度（128 * 2）

/*-----------------------------------------------------------
 * 中断配置 - STM32F4 特定
 *----------------------------------------------------------*/

// STM32F4 使用 4 位优先级 (0-15)
#define configPRIO_BITS                         4 // STM32 使用4位优先级

// 最低中断优先级 (数字越大优先级越低)
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY     0x0F// 最低优先级（数值15）

// 允许调用 FreeRTOS API 的最高中断优先级
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY 5  // 可调用FreeRTOS API的最高优先级

// 实际的优先级数值
#define configKERNEL_INTERRUPT_PRIORITY         (configLIBRARY_LOWEST_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))
#define configMAX_SYSCALL_INTERRUPT_PRIORITY    (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))

/*-----------------------------------------------------------
 * 调试配置
 *----------------------------------------------------------*/
#define configASSERT(x) \
    if((x) == 0) { \
        taskDISABLE_INTERRUPTS(); \
        for(;;); \
    }

/* 任务标签 */
#define configUSE_APPLICATION_TASK_TAG         0

/* 递归互斥体继承 */
#define configINHERIT_CALLER_PRIORITY          0

/* 队列和信号量注册 */
#define configQUEUE_REGISTRY_SIZE              0


#define INCLUDE_vTaskDelete                    1    //开启vTaskDelete编译
#define INCLUDE_vTaskDelay                     1    //开启vTaskDelay编译

/* 空闲任务栈大小 */
#define configIDLE_TASK_STACK_SIZE             configMINIMAL_STACK_SIZE

#define PRIO_IDLE        0     // 空闲任务
#define PRIO_LOWEST      1     // 最低优先级任务
#define PRIO_LOW_MORE    2     
#define PRIO_LOW         3
#define PRIO_NORMAL      4     // 普通优先级
#define PRIO_HIGH        5     // 高优先级
#define PRIO_HIGH_MORE   6      
#define PRIO_HIGHEST     7     // 最高优先级
#define PRIO_ISR_HANDLER 8     // ISR处理任务
#define PRIO_TIMER       9     // 定时器守护任务

#define vPortSVCHandler    SVC_Handler
#define xPortPendSVHandler PendSV_Handler

#endif /* FREERTOS_CONFIG_H */