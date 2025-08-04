/*
 * tim.c
 *
 *  Created on: Jul 27, 2025
 *      Author: user
 */
#include "tim.h"
#include "main.h"
#include "adc_commands.h"

// External declarations
extern ADC_HandleTypeDef hadc1;


void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM6)
    {
        // Trigger ADC conversion via timer
        HAL_ADC_Start(&hadc1);
        if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
        {
            uint32_t val = HAL_ADC_GetValue(&hadc1);
                    // Store the value in the global variable
        adc_current_value = val;
            
            // LED control based on ADC value (threshold at ~2.5V)
            if (val > 3103)
                HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
            else
                HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
        }
        HAL_ADC_Stop(&hadc1);
    }
}


