// parser.c
#include "parser.h"
#include "main.h"
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "i2c_commands.h"
#include "spi_commands.h"
#include "adc_commands.h"
#include "dac_commands.h"
#include "pwm_commands.h"
#include "gpio_commands.h"
#include "debug_commands.h"
#include "app_manager.h"
#include "utils.h"
#include "stm32g474xx.h"
#include <stdarg.h>

#define UART_BUF_SIZE 128
// --- Function Prototypes ---
static void handle_command(const char *cmd);

// UART handle (extern from main)
extern UART_HandleTypeDef huart2;

// UART receive buffer and state
static char uart_rx_buf[UART_BUF_SIZE];
static uint8_t uart_rx_index = 0;
static uint8_t uart_rx_data;

// --- UART Send Utilities ---
void float_to_string(float value, int digits, char *buffer, int bufsize) {
    // Manual float to string conversion without printf float support
    int pos = 0;
    
    // Handle negative numbers
    if (value < 0) {
        buffer[pos++] = '-';
        value = -value;
    }
    
    // Integer part
    int int_part = (int)value;
    
    // Convert integer part to string
    char int_str[16];
    int int_len = 0;
    if (int_part == 0) {
        int_str[int_len++] = '0';
    } else {
        int temp = int_part;
        while (temp > 0) {
            int_str[int_len++] = '0' + (temp % 10);
            temp /= 10;
        }
        // Reverse the string
        for (int i = 0; i < int_len / 2; i++) {
            char temp = int_str[i];
            int_str[i] = int_str[int_len - 1 - i];
            int_str[int_len - 1 - i] = temp;
        }
    }
    
    // Copy integer part
    for (int i = 0; i < int_len && pos < bufsize - 1; i++) {
        buffer[pos++] = int_str[i];
    }
    
    // Decimal part (2 digits)
    if (digits > 0 && pos < bufsize - 1) {
        buffer[pos++] = '.';
        
        float decimal_part = value - int_part;
        int decimal_int = (int)(decimal_part * 100 + 0.5);
        
        // Ensure decimal_int is between 0 and 99
        if (decimal_int >= 100) decimal_int = 99;
        if (decimal_int < 0) decimal_int = 0;
        
        // Convert decimal part to string
        buffer[pos++] = '0' + (decimal_int / 10);
        if (pos < bufsize - 1) {
            buffer[pos++] = '0' + (decimal_int % 10);
        }
    }
    
    buffer[pos] = '\0';
}

void uart_send(const char *msg) {
    HAL_UART_Transmit(&huart2, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
}
//send formatted string to uart
void uart_send_formatted(const char *format, ...) {
    va_list args;
    va_start(args, format);
    vsprintf(uart_rx_buf, format, args);
    va_end(args);
    uart_send(uart_rx_buf);
}



void uart_send_double(double value) {
    char buffer[32];
    float_to_string((float)value, 2, buffer, sizeof(buffer));
    uart_send(buffer);
}

void uart_send_float(float value) {
    char buffer[32];
    
    // Check if value is valid
    if (value != value) { // NaN check
        uart_send("NaN");
        return;
    }
    if (value > 1e6 || value < -1e6) {
        uart_send("INF");
        return;
    }
    
    float_to_string(value, 2, buffer, sizeof(buffer));
    uart_send(buffer);
}

void uart_send_int(int value) {
    char buffer[20];
    snprintf(buffer, sizeof(buffer), "%d", value);
    uart_send(buffer);
}

void uart_send_byte(uint8_t value) {
    char buffer[20];
    snprintf(buffer, sizeof(buffer), "%d", value);
    uart_send(buffer);
}

void uart_send_byte_array(uint8_t *data, uint16_t length) {
    for (uint16_t i = 0; i < length; i++) {
        uart_send_byte(data[i]);
        uart_send(" ");
    }
    uart_send("\r\n");
}

// Test function to verify float formatting support
void test_float_formatting(void) {
    float test_float = 3.14159f;
    double test_double = 2.71828;
    
    // Test direct float formatting
    uart_send_formatted("Float test: %f\r\n", test_float);
    uart_send_formatted("Double test: %f\r\n", test_double);
    uart_send_formatted("Float with 2 decimals: %.2f\r\n", test_float);
    uart_send_formatted("Scientific notation: %e\r\n", test_float);
    
    // Test custom float functions
    uart_send("Custom float: ");
    uart_send_float(test_float);
    uart_send("\r\n");
    
    uart_send("Custom double: ");
    uart_send_double(test_double);
    uart_send("\r\n");
}

// --- Utility Functions ---
// Use utility functions instead of local implementations

// --- Parsing Utilities ---
// Use utility functions instead of local implementations

// --- UART Parser Core ---
void start_uart_parser(void) {
    uart_rx_index = 0;
    HAL_UART_Receive_IT(&huart2, &uart_rx_data, 1);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance != USART2) return;
    if (uart_rx_data == '\n' || uart_rx_data == '\r') {
        uart_rx_buf[uart_rx_index] = 0;
        if (uart_rx_index > 0) handle_command(uart_rx_buf);
        uart_rx_index = 0;
    } else if (uart_rx_index < UART_BUF_SIZE - 1) {
        uart_rx_buf[uart_rx_index++] = uart_rx_data;
    } else {
        uart_rx_index = 0;
    }
    HAL_UART_Receive_IT(&huart2, &uart_rx_data, 1);
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == USART2) {
        uart_rx_index = 0;
        HAL_UART_Receive_IT(&huart2, &uart_rx_data, 1);
    }
}

// --- Command Handling ---
static const char *help_string =             
	"\r\n=== STM32G474 Command Help ===\r\n"
	"System Commands:\r\n"
	"  status                                 - Show system status\r\n"
	"  health                                 - Perform health check\r\n"
	"  reset                                  - Reset all peripherals\r\n"
	"ADC Commands:\r\n"
	"  adc.read                               - Read current ADC value\r\n"
	"  adc.single                             - Perform single ADC conversion\r\n"
	"  adc.start                              - Start continuous ADC monitoring\r\n"
	"  adc.stop                               - Stop continuous ADC monitoring\r\n"
	"DAC Commands:\r\n"
	"  dac.set <value>                        - Set DAC output (0-4095)\r\n"
	"  dac.volt <voltage>                     - Set DAC voltage (0.0-3.3V)\r\n"
	"  dac.start                              - Start DAC output\r\n"
	"  dac.stop                               - Stop DAC output\r\n"
	"  dac.read                               - Read current DAC value\r\n"
	"PWM Commands:\r\n"
	"  pwm.freq <freq>                       - Set PWM frequency (6k-3M Hz)\r\n"
	"  pwm.freq.3k                           - Set to 3kHz\r\n"
	"  pwm.freq.30k                          - Set to 30kHz\r\n"
	"  pwm.freq.300k                         - Set to 300kHz\r\n"
	"  pwm.freq.3m                           - Set to 3MHz\r\n"
	"  pwm.start                             - Start PWM output\r\n"
	"  pwm.stop                              - Stop PWM output\r\n"
	"  pwm.read                              - Read PWM status\r\n"
	"  pwm.duty <percent>                     - Set duty cycle (1-99%)\r\n"
	"GPIO Commands:\r\n"
	"  gpio.mems.on                          - Turn on MEMS_EN (PC0)\r\n"
	"  gpio.mems.off                         - Turn off MEMS_EN (PC0)\r\n"
	"  gpio.mems.toggle                      - Toggle MEMS_EN (PC0)\r\n"
	"  gpio.mems.status                      - Check MEMS_EN status\r\n"
	"I2C Commands:\r\n"
	"  i2c.read  <addr> <reg> <len>           - Read bytes from I2C device\r\n"
	"    e.g. i2c.read  0xA2 0x60 10\r\n"
	"  i2c.write <addr> <reg> <d1,d2,...>     - Write bytes to I2C device\r\n"
	"    e.g. i2c.write 0xA0 0x10 0x12,0x34\r\n"
	"SPI Commands:\r\n"
	"  spi.<bytes>?<len>                      - Raw SPI write/read\r\n"
	"    e.g. spi.0x03,0x00,0x10?4\r\n"
	"  spi.m95.write <addr> <d1,d2,...>       - Write to M95 EEPROM (auto WREN)\r\n"
	"    e.g. spi.m95.write 0x0100 0xAA,0xBB\r\n"
	"  spi.m95.read  <addr> <len>             - Read from M95 EEPROM\r\n"
	"    e.g. spi.m95.read  0x0100 4\r\n"
	"  spi.m95.status                         - Read M95 status register\r\n"
	"  spi.dac.init                           - Initialize AD5664R DAC\r\n"
	"  spi.dac.all <v1,v2,v3,v4>              - Write 4 values to AD5664R DAC\r\n"
	"    e.g. spi.dac.all 0x0000,0x8000,0xFFFF,0x7FFF\r\n"
	"Other:\r\n"
	"  test.float                             - Test float formatting support\r\n"
	"Debug Commands:\r\n"
	"  debug.start                            - Turn all pins to GPIO output\r\n"
	"  debug.stop                             - Reset the MCU\r\n"
	"  debug.gpio.<PIN>                       - Toggle specific pin\r\n"
	"  debug.list                             - List available pins\r\n"
	"  debug.status                           - Show debug mode status\r\n"
	"    e.g. debug.gpio.PA7\r\n"
	"  help or ?                              - Show this help\r\n"
	"===============================\r\n";


static void handle_command(const char *cmd) {
    // Create a local copy for modification
    char cmd_copy[UART_BUF_SIZE];
    strncpy(cmd_copy, cmd, UART_BUF_SIZE - 1);
    cmd_copy[UART_BUF_SIZE - 1] = '\0';
    
    utils_trim_spaces(cmd_copy);
    utils_convert_to_lowercase(cmd_copy);
    if (strlen(cmd_copy) == 0) return;

    if (utils_strcasecmp(cmd_copy, "help") == 0 || utils_strcasecmp(cmd_copy, "?") == 0) {
        uart_send(help_string);
        return;
    }

    if (strncmp(cmd_copy, "i2c.read", 8) == 0 || strncmp(cmd_copy, "i2c.write", 9) == 0) {
        handle_i2c_command(cmd_copy);
        return;
    }

    if (strncmp(cmd_copy, "spi.", 4) == 0) {
        handle_spi_command(cmd_copy + 4);
        return;
    }

    if (strncmp(cmd_copy, "adc.", 4) == 0) {
        handle_adc_command(cmd_copy + 4);
        return;
    }

    if (strncmp(cmd_copy, "dac.", 4) == 0) {
        handle_dac_command(cmd_copy + 4);
        return;
    }

    if (strncmp(cmd_copy, "pwm.", 4) == 0) {
        handle_pwm_command(cmd_copy + 4);
        return;
    }

    if (strncmp(cmd_copy, "gpio.", 5) == 0) {
        handle_gpio_command(cmd_copy + 5);
        return;
    }

    if (strncmp(cmd_copy, "debug.", 6) == 0) {
        handle_debug_command(cmd_copy + 6);
        return;
    }

    if (utils_strcasecmp(cmd_copy, "test.float") == 0) {
        test_float_formatting();
        return;
    }

    if (utils_strcasecmp(cmd_copy, "status") == 0) {
        char status_buffer[512];
        if (app_get_status_string(status_buffer, sizeof(status_buffer)) == APP_OK) {
            uart_send(status_buffer);
        } else {
            uart_send("ERR: Failed to get status\r\n");
        }
        return;
    }

    if (utils_strcasecmp(cmd_copy, "health") == 0) {
        if (app_health_check() == APP_OK) {
            uart_send("Health check: OK\r\n");
        } else {
            uart_send("Health check: FAILED\r\n");
        }
        return;
    }

    if (utils_strcasecmp(cmd_copy, "reset") == 0) {
        uart_send("Resetting MCU...\r\n");
        HAL_Delay(100);  // Give time for UART to send
        HAL_NVIC_SystemReset();
        return;
    }

    uart_send("ERR: Unknown command. Type 'help' for list.\r\n");
}


// End of file 
