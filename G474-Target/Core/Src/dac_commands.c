// dac_commands.c
#include "dac_commands.h"
#include "main.h"
#include "parser.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

// DAC resolution is 12-bit (0-4095)
#define DAC_RESOLUTION 4095
#define DAC_VREF 3.3f

void handle_dac_command(const char *args) {
    if (strncmp(args, "set", 3) == 0) {
        // Command: dac.set <value> - Set DAC output value (0-4095)
        const char *value_str = args + 3;
        while (*value_str == ' ') value_str++; // Skip spaces
        
        uint32_t value = (uint32_t)strtol(value_str, NULL, 10);
        if (value > DAC_RESOLUTION) {
            uart_send("ERR: DAC value must be 0-4095\r\n");
            return;
        }
        
        // Set DAC value using direct register access
        DAC2->DHR12R1 = value;
        
        // Calculate voltage using integer arithmetic
        unsigned long voltage_mv = (value * 3300) / DAC_RESOLUTION;
        int voltage_int = voltage_mv / 1000;
        int voltage_decimal = (voltage_mv % 1000) / 10;
        uart_send_formatted("DAC set to %lu (%d.%02dV)\r\n", value, voltage_int, voltage_decimal);
        
        // Check if DAC is enabled
        if (DAC2->CR & DAC_CR_EN1) {
            uart_send("DAC is enabled and outputting\r\n");
        } else {
            uart_send("DAC is ready but not started - use 'dac.start' to enable output\r\n");
        }
        
    } else if (strncmp(args, "volt", 4) == 0) {
        // Command: dac.volt <voltage> - Set DAC output voltage (0.0-3.3V)
        const char *voltage_str = args + 4;
        while (*voltage_str == ' ') voltage_str++; // Skip spaces
        
        float voltage = atof(voltage_str);
        if (voltage < 0.0f || voltage > DAC_VREF) {
            uart_send("ERR: Voltage must be 0.0-3.3V\r\n");
            return;
        }
        
        uint32_t value = (uint32_t)(voltage * DAC_RESOLUTION / DAC_VREF + 0.5f);
        if (value > DAC_RESOLUTION) value = DAC_RESOLUTION;
        
        // Set DAC value using direct register access
        DAC2->DHR12R1 = value;
        
        // Calculate voltage using integer arithmetic
        unsigned long voltage_mv = (value * 3300) / DAC_RESOLUTION;
        int voltage_int = voltage_mv / 1000;
        int voltage_decimal = (voltage_mv % 1000) / 10;
        uart_send_formatted("DAC set to %d.%02dV (%lu)\r\n", voltage_int, voltage_decimal, value);
        
    } else if (strncmp(args, "start", 5) == 0) {
        // Command: dac.start - Start DAC output
        DAC2->CR |= DAC_CR_EN1;  // Enable DAC channel 1
        uart_send("DAC started\r\n");
        
    } else if (strncmp(args, "stop", 4) == 0) {
        // Command: dac.stop - Stop DAC output
        DAC2->CR &= ~DAC_CR_EN1;  // Disable DAC channel 1
        uart_send("DAC stopped\r\n");
        
    } else if (strncmp(args, "read", 4) == 0) {
        // Command: dac.read - Read current DAC value
        uint32_t value = DAC2->DOR1;  // Read data output register
        // Calculate voltage using integer arithmetic
        unsigned long voltage_mv = (value * 3300) / DAC_RESOLUTION;
        int voltage_int = voltage_mv / 1000;
        int voltage_decimal = (voltage_mv % 1000) / 10;
        uart_send_formatted("DAC Value: %lu (%d.%02dV)\r\n", value, voltage_int, voltage_decimal);
        
        // Check DAC state
        if (DAC2->CR & DAC_CR_EN1) {
            uart_send("DAC State: Enabled and outputting\r\n");
        } else {
            uart_send("DAC State: Disabled\r\n");
        }
        
    } else {
        uart_send("ERR: Unknown DAC command. Available: set, volt, start, stop, read\r\n");
    }
} 