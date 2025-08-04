#include "button.h"
#include "led_ctrl.h"
#include "main.h"

void BUTTON_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == Reset_Pin)
    {
        LED_SetState(0);
        LED_SetBlinkInterval(500);
    }
} 