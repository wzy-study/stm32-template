#ifndef _BSP_LED_H_
#define _BSP_LED_H_

#include "gpio.h"

void BSP_LED_Init(void);
void BSP_LED_Open(void);
void BSP_LED_Close(void);
void BSP_LED_Toggle(void);
void BSP_RGB_WhiteLight(void);
void BSP_RGB_RedLight(void);
void BSP_RGB_GreenLight(void);
void BSP_RGB_BlueLight(void);
void BSP_RGB_YellowLight(void);
void BSP_RGB_PurpleLight(void);
void BSP_RGB_CynaLight(void);
void BSP_RGB_Close(void);

#endif