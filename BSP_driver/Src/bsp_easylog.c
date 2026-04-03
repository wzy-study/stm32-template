#include "bsp_easylog.h"
#include "usart.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "elog.h"

static SemaphoreHandle_t elog_mutex = NULL;
static char time_str[20] = {0};
ElogErrCode  BSP_Easylog_portInit(void)
{
    ElogErrCode result = ELOG_NO_ERR;
    MX_USART2_UART_Init();
    elog_mutex = xSemaphoreCreateMutex();
    elog_set_fmt(ELOG_LVL_ASSERT, ELOG_FMT_ALL);
    elog_set_fmt(ELOG_LVL_ERROR, ELOG_FMT_ALL);
    elog_set_fmt(ELOG_LVL_WARN, ELOG_FMT_ALL);
    elog_set_fmt(ELOG_LVL_INFO, ELOG_FMT_ALL);
    elog_set_fmt(ELOG_LVL_DEBUG, ELOG_FMT_ALL);
    elog_set_fmt(ELOG_LVL_VERBOSE, ELOG_FMT_ALL);
    elog_start();
    log_i("EasyLogger", "EasyLogger v%s initialized", ELOG_SW_VERSION);
    return result;
}

void BSP_Easylog_portDeinit(void)
{
    if (elog_mutex != NULL) {
        vSemaphoreDelete(elog_mutex);
        elog_mutex = NULL;
    }
}

void BSP_Easylog_Output(const char *log, size_t size)
{
    HAL_UART_Transmit(&huart2, (uint8_t *)log, size, HAL_MAX_DELAY);
}

void BSP_Easylog_Output_lock(void)
{
    if (elog_mutex != NULL) {
        xSemaphoreTake(elog_mutex, portMAX_DELAY);
    }
}

void BSP_Easylog_Output_Unlock(void)
{
    if (elog_mutex != NULL) {
        xSemaphoreGive(elog_mutex);
    }
}

const char *BSP_Easylog_GitTime(void)
{
    TickType_t ticks = xTaskGetTickCount();
    uint32_t total_ms = ticks * 1000 / configTICK_RATE_HZ;
    uint32_t seconds = total_ms / 1000;
    uint32_t milliseconds = total_ms % 1000;
    
    snprintf(time_str, sizeof(time_str), "%lu.%03lu", seconds, milliseconds);
    return time_str;
}

const char *BSP_Easylog_get_p_info(void)
{
    return "STM32";
}

const char *BSP_Easylog_get_t_info(void)
{
     /* 获取当前任务名 */
    TaskHandle_t current_task = xTaskGetCurrentTaskHandle();
    
    if (current_task != NULL) {
        /* FreeRTOS 10.0.0+ 可以直接获取任务名 */
        #if (tskKERNEL_VERSION_MAJOR >= 10)
            return pcTaskGetName(current_task);
        #else
            /* 旧版本FreeRTOS，需要自己实现 */
            static char task_name[configMAX_TASK_NAME_LEN];
            vTaskGetTaskName(current_task, task_name, configMAX_TASK_NAME_LEN);
            return task_name;
        #endif
    }
    
    return "N/A";
}

