// adc_commands.h
#ifndef ADC_COMMANDS_H
#define ADC_COMMANDS_H

#include "stm32g4xx_hal.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void handle_adc_command(const char *args);
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc);
extern volatile unsigned long adc_current_value;

#ifdef __cplusplus
}
#endif

#endif // ADC_COMMANDS_H 