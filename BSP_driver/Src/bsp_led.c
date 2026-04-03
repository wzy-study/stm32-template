#include "bsp_led.h"

void BSP_LED_Init(void)
{
    MX_GPIO_Init();
}

void BSP_LED_Open(void)
{
    LED_Open();
}
void BSP_LED_Close(void)
{
    LED_Close();
}
void BSP_LED_Toggle(void)
{
    LED_Toggle();
}

void BSP_RGB_WhiteLight(void)
{
    LED_R_Open();
    LED_G_Open();
    LED_B_Open();
}

void BSP_RGB_RedLight(void)
{
    LED_R_Open();
    LED_G_Close();
    LED_B_Close();
}
void BSP_RGB_GreenLight(void)
{
    LED_R_Close();
    LED_G_Open();
    LED_B_Close();
}
void BSP_RGB_BlueLight(void)
{
    LED_R_Close();
    LED_G_Close();
    LED_B_Open();
}
void BSP_RGB_YellowLight(void)
{
    LED_R_Open();
    LED_G_Open();
    LED_B_Close();
}
void BSP_RGB_Close(void)
{
    LED_R_Close();
    LED_G_Close();
    LED_B_Close();
}

void BSP_RGB_PurpleLight(void)
{
    LED_R_Open();
    LED_G_Close();
    LED_B_Open();
}

void BSP_RGB_CynaLight(void)
{
    LED_R_Close();
    LED_G_Open();
    LED_B_Open();
}


