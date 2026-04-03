#ifndef _FREERTOS_TASK_H_
#define _FREERTOS_TASK_H_

#include "bsp_led.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "timers.h"
#include "semphr.h"
#include "event_groups.h"
#include "FreeRTOSConfig.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "elog.h"

typedef struct {
    TaskFunction_t pxTaskCode;
    const char * const name; 
    uint16_t usStackDepth;
    void *const pvParameters;
    uint8_t priority;
    TaskHandle_t *const pxCreateTask;
    bool enabled;
} TaskEntry_t;

void apptaskCreate(void);
#endif