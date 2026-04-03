#ifndef _BSP_UART_H_
#define _BSP_UART_H_
#include "usart.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "elog.h"
#include "stm32f4xx_hal.h"
#include <stdio.h>

ElogErrCode BSP_Easylog_portInit(void);
void BSP_Easylog_portDeinit(void);
void BSP_Easylog_Output(const char *log, size_t size);
void BSP_Easylog_Output_lock(void);
void BSP_Easylog_Output_Unlock(void);
const char *BSP_Easylog_GitTime(void);
const char *BSP_Easylog_get_p_info(void);
const char *BSP_Easylog_get_t_info(void);
#endif
