#ifndef PARSER_H
#define PARSER_H

#include <stdint.h>
#include "stm32g4xx_hal.h"

void start_uart_parser(void);
void uart_send(const char *msg);
void uart_send_formatted(const char *format, ...);  
void uart_send_double(double value);
void uart_send_int(int value);
void uart_send_byte(uint8_t value);
void uart_send_byte_array(uint8_t *data, uint16_t length);

// Test function for float formatting
void test_float_formatting(void);

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart);
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart);

#endif // PARSER_H 