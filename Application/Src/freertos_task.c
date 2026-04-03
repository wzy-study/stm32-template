#include "freertos_task.h"
#include "bsp_led.h"
#include "elog.h"
#include <stdbool.h>

#define LOG_TAG "task"

void vtask_Startup(void *p);
void vtaskLED(void * pvParameters);
void vtaskLED_RGB(void *pvParameters);
void vtaskEasylog(void *argument);

void apptaskCreate(void)
{
    TaskHandle_t * xStartUpHandle = NULL;
    BaseType_t status;
    status = xTaskCreate(vtask_Startup,"StartUpTask",256,NULL,PRIO_ISR_HANDLER,xStartUpHandle);
    if(status != pdPASS)
    {
        printf("StartUpTask creation failed!\r\n");
        Error_Handler();
    }
}

void vtask_Startup(void *p)
{
    BaseType_t status = 0;
    TaskHandle_t xLEDHandle = NULL;
    TaskHandle_t xLED_RGBHandle = NULL;
    TaskHandle_t xEasylogHandle = NULL;
    TaskEntry_t xtaskConfigTable[3] = {
        {vtaskLED, "LED_Task", 128, NULL, PRIO_LOWEST, &xLEDHandle, true},
        {vtaskLED_RGB, "LED_RGB_Task", 128, NULL, PRIO_LOWEST, &xLED_RGBHandle, true},
        {vtaskEasylog,"Easylog_Task",256,NULL,PRIO_LOWEST,&xEasylogHandle,true}
    };
    uint16_t size_table = sizeof(xtaskConfigTable)/sizeof(xtaskConfigTable[0]);
    int i = 0;
    for(i = 0; i < size_table; i++) {
        if(xtaskConfigTable[i].enabled)
        {
            status = xTaskCreate(xtaskConfigTable[i].pxTaskCode,
                            xtaskConfigTable[i].name, 
                            xtaskConfigTable[i].usStackDepth, 
                            xtaskConfigTable[i].pvParameters,
                            xtaskConfigTable[i].priority,
                            xtaskConfigTable[i].pxCreateTask);
            if(status != pdPASS)
            {
                printf("%s creation failed!\r\n",xtaskConfigTable[i].name);
                Error_Handler();
            }
        }
    }
    vTaskDelete(NULL);
}
void vtaskLED( void * pvParameters )
{
    BSP_LED_Init();
    while(1)
    {   
        BSP_LED_Toggle();
        vTaskDelay(pdMS_TO_TICKS(500)); 
    }
    
}
void vtaskLED_RGB(void * pvParameters)
{
    uint8_t i = 0;
    while(1)
    {
        switch(i)
        {
            case 0:BSP_RGB_WhiteLight();
            break;
            case 1:BSP_RGB_RedLight();
            break;
            case 2:BSP_RGB_GreenLight();
            break;
            case 3:BSP_RGB_BlueLight();
            break;
            case 4:BSP_RGB_YellowLight();
            break;
            case 5:BSP_RGB_PurpleLight();
            break;
            case 6:BSP_RGB_CynaLight();
            break;
            case 7:BSP_RGB_Close();
            break;
            default:i = 0;
            break;
        }
        i++;
        vTaskDelay(pdMS_TO_TICKS(500)); 
    }
}
void vtaskEasylog(void *argument) {
    /* 初始化EasyLogger */
    elog_init();
    elog_start();
    /* 等待系统稳定 */
    vTaskDelay(pdMS_TO_TICKS(1000));
    /* 测试日志输出 */
    log_i("FreeRTOS started, kernel v%d.%d.%d", 
          tskKERNEL_VERSION_MAJOR, tskKERNEL_VERSION_MINOR, tskKERNEL_VERSION_BUILD);
    
    for (;;) {
        log_d("Log task running, heap free: %u", xPortGetFreeHeapSize());
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}


