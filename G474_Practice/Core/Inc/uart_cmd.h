#ifndef UART_CMD_H
#define UART_CMD_H

#include "stm32g4xx_hal.h"

void UARTCMD_Init(UART_HandleTypeDef *huart);
void UARTCMD_ProcessChar(uint8_t c);

#endif 