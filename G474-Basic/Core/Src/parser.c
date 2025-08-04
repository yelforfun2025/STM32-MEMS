// parser.c
#include "parser.h"
#include "main.h"
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "i2c_commands.h"
#include "spi_commands.h"
#include "stm32g474xx.h"
#include <stdarg.h>

#define UART_BUF_SIZE 128
// --- Function Prototypes ---
static void handle_command(char *cmd);

// UART handle (extern from main)
extern UART_HandleTypeDef huart2;

// UART receive buffer and state
static char uart_rx_buf[UART_BUF_SIZE];
static uint8_t uart_rx_index = 0;
static uint8_t uart_rx_data;

// --- UART Send Utilities ---
void float_to_string(float value, int digits, char *buffer, int bufsize) {
    int int_part = (int)value;
    int multiplier = 1;
    for (int i = 0; i < digits; i++) multiplier *= 10;
    int float_part = (int)((value - int_part) * multiplier);
    if (float_part < 0) float_part = -float_part;
    snprintf(buffer, bufsize, "%d.%0*d", int_part, digits, float_part);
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

// --- Utility Functions ---
static void trim_spaces_and_lower(char *str) {
    // Remove leading spaces
    char *start = str;
    while (isspace((unsigned char)*start)) start++;

    // If the string is all spaces
    if (*start == 0) {
        *str = 0;
        return;
    }

    // Remove trailing spaces
    char *end = start + strlen(start) - 1;
    while (end > start && isspace((unsigned char)*end)) end--;
    *(end + 1) = 0;

    // Shift the trimmed string to the beginning and convert to lowercase
    char *dst = str;
    while (*start) {
        *dst++ = tolower((unsigned char)*start++);
    }
    *dst = 0;
}

// --- Parsing Utilities ---
uint8_t parse_byte(const char *s) {
    if (strstr(s, "0x") == s || strstr(s, "0X") == s) return (uint8_t)strtol(s, NULL, 16);
    if (*s == '0' && isdigit((unsigned char)*(s + 1))) return (uint8_t)strtol(s, NULL, 8);
    return (uint8_t)strtol(s, NULL, 10);
}

int parse_byte_list(const char *list_str, uint8_t *buf, int max_len) {
    char input_copy[128];
    strncpy(input_copy, list_str, sizeof(input_copy));
    input_copy[sizeof(input_copy) - 1] = 0;
    char *token = strtok(input_copy, ",");
    int count = 0;
    while (token && count < max_len) {
        while (*token == ' ') token++;
        buf[count++] = parse_byte(token);
        token = strtok(NULL, ",");
    }
    return count;
}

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
	"  spi.dac.all <v1,v2,v3,v4>              - Write 4 values to AD5664R DAC\r\n"
	"    e.g. spi.dac.all 0x0000,0x8000,0xFFFF,0x7FFF\r\n"
	"Other:\r\n"
	"  help or ?                              - Show this help\r\n"
	"===============================\r\n";


static void handle_command(char *cmd) {
    trim_spaces_and_lower(cmd);
    if (strlen(cmd) == 0) return;

    if (strcasecmp(cmd, "help") == 0 || strcasecmp(cmd, "?") == 0) {
        uart_send(help_string);
        return;
    }

    if (strncmp(cmd, "i2c.read", 8) == 0 || strncmp(cmd, "i2c.write", 9) == 0) {
        handle_i2c_command(cmd);
        return;
    }

    if (strncmp(cmd, "spi.", 4) == 0) {
        handle_spi_command(cmd + 4);
        return;
    }

    uart_send("ERR: Unknown command. Type 'help' for list.\r\n");
}


// End of file 
