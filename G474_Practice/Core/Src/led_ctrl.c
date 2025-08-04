#include "led_ctrl.h"
#include "main.h"

static uint32_t blink_interval = 500;
static uint32_t last_toggle_tick = 0;
static uint8_t blinking = 1;

void LED_Init(void)
{
    HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);
}

void LED_SetBlinkInterval(uint32_t interval_ms)
{
    blink_interval = interval_ms;
}

void LED_SetState(uint8_t on)
{
    blinking = 0;
    HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, on ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void LED_Update(void)
{
    if (!blinking) return;

    if (HAL_GetTick() - last_toggle_tick >= blink_interval)
    {
        HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
        last_toggle_tick = HAL_GetTick();
    }
}

void LED_EnableBlink(uint8_t enable)
{
    blinking = enable;
}

uint8_t LED_IsBlinking(void)
{
    return blinking;
}

uint8_t LED_GetState(void)
{
    return HAL_GPIO_ReadPin(LED_GPIO_Port, LED_Pin);
}

uint32_t LED_GetBlinkInterval(void)
{
    return blink_interval;
} 