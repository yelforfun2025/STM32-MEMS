#ifndef LED_CTRL_H
#define LED_CTRL_H

#include "stm32g4xx_hal.h"

void LED_Init(void);
void LED_Update(void);
void LED_SetBlinkInterval(uint32_t interval_ms);
void LED_SetState(uint8_t on);  // 1=ON, 0=OFF
void LED_EnableBlink(uint8_t enable);  // 1=Enable, 0=Disable

// Getter functions for status
uint8_t LED_IsBlinking(void);
uint8_t LED_GetState(void);
uint32_t LED_GetBlinkInterval(void);

#endif 