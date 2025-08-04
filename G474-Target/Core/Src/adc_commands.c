// adc_commands.c
#include "adc_commands.h"
#include "main.h"
#include "parser.h"
#include <string.h>
#include <stdio.h>

// Global variable to store the current ADC value
volatile unsigned long adc_current_value = 0;

// ADC handle (extern from main)
extern ADC_HandleTypeDef hadc1;

void handle_adc_command(const char *args) {
    if (strncmp(args, "read", 4) == 0) {
        // Command: adc.read
        uart_send_formatted("ADC Value: %lu\r\n", adc_current_value);
        
        // Calculate voltage in millivolts and convert to display format
        unsigned long voltage_mv = (adc_current_value * 3300) / 4095;
        int voltage_int = voltage_mv / 1000;
        int voltage_decimal = (voltage_mv % 1000) / 10;
        
        uart_send("ADC Voltage: ");
        uart_send_formatted("%d.%02dV\r\n", voltage_int, voltage_decimal);
    } else if (strncmp(args, "start", 5) == 0) {
        // Command: adc.start - Start continuous monitoring
        HAL_ADC_Start_IT(&hadc1);
        uart_send("ADC continuous monitoring started\r\n");
    } else if (strncmp(args, "stop", 4) == 0) {
        // Command: adc.stop - Stop continuous monitoring
        HAL_ADC_Stop_IT(&hadc1);
        uart_send("ADC continuous monitoring stopped\r\n");
    } else if (strncmp(args, "single", 6) == 0) {
        // Command: adc.single - Single conversion
        HAL_ADC_Start(&hadc1);
        if (HAL_ADC_PollForConversion(&hadc1, 100) == HAL_OK) {
            adc_current_value = HAL_ADC_GetValue(&hadc1);
            uart_send_formatted("Single ADC Value: %lu\r\n", adc_current_value);
            
            // Manual voltage calculation for single conversion
            unsigned long voltage_mv = (adc_current_value * 3300) / 4095;
            int voltage_int = voltage_mv / 1000;
            int voltage_decimal = (voltage_mv % 1000) / 10;
            
            uart_send("ADC Voltage: ");
            uart_send_formatted("%d.%02dV\r\n", voltage_int, voltage_decimal);
        } else {
            uart_send("ADC conversion timeout\r\n");
        }
        HAL_ADC_Stop(&hadc1);
    } else {
        uart_send("ERR: Unknown ADC command. Available: read, start, stop, single\r\n");
    }
}

// ADC conversion complete callback
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc) {
    if (hadc->Instance == ADC1) {
        adc_current_value = HAL_ADC_GetValue(&hadc1);
        // Optional: Send value via UART if continuous monitoring is active
        // uart_send_formatted("ADC: %lu\r\n", adc_current_value);
    }
} 