#ifndef UART_PARSER_H
#define UART_PARSER_H

#include "main.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

// Command types
typedef enum {
    CMD_SPI_READ,
    CMD_SPI_WRITE,
    CMD_GPIO_READ,
    CMD_GPIO_WRITE,
    CMD_UNKNOWN
} command_type_t;

// Command structure
typedef struct {
    command_type_t type;
    uint32_t address;
    uint32_t length;
    uint8_t data[32];  // Max 32 bytes for SPI data
    uint8_t data_count;
    uint32_t gpio_value;
} command_t;

// Function declarations
void uart_parser_init(void);
void uart_parser_reset(void);
void uart_parser_process(char* command_str);
void uart_parser_send_response(const char* response);
void uart_parser_send_ok(const char* data);
void uart_parser_send_error(const char* message);

// External functions to be implemented in other files
extern void parser_spi_read(uint32_t length);
extern void parser_spi_write(uint8_t* data, uint8_t data_count);
extern void parser_spi_transfer(uint8_t* tx_data, uint8_t* rx_data, uint8_t length);
extern void parser_gpio_read(void);
extern void parser_gpio_write(uint32_t value);

// UART receive callback function
void uart_parser_rx_callback(uint8_t data);

#endif // UART_PARSER_H
