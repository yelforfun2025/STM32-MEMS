#include "parser_gpio.h"
#include "uart_parser.h"
#include "parser_spi.h"
#include <string.h>
#include <stdlib.h>

// Convert string to number (decimal, hex, binary)
static uint32_t parse_number(const char* str) {
    if (strncmp(str, "0x", 2) == 0) {
        return strtoul(str, NULL, 16);
    } else if (strncmp(str, "0b", 2) == 0) {
        return strtoul(str + 2, NULL, 2);
    } else {
        return strtoul(str, NULL, 10);
    }
}

// Read PB6 state
GPIO_PinState gpio_read_pb6(void) {
    return HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_6);
}

// Write to PB6
void gpio_write_pb6(GPIO_PinState state) {
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, state);
}

// Write to PB10 (MEMS enable)
void gpio_write_pb10(GPIO_PinState state) {
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, state);
}

// Parse and execute GPIO read command
void parser_gpio_read(void) {
    GPIO_PinState state = gpio_read_pb6();
    char response[16];
    
    snprintf(response, sizeof(response), "%d", (state == GPIO_PIN_SET) ? 1 : 0);
    uart_parser_send_ok(response);
}

// Parse and execute GPIO write command
void parser_gpio_write(uint32_t value) {
    GPIO_PinState state = (value == 1) ? GPIO_PIN_SET : GPIO_PIN_RESET;
    gpio_write_pb6(state);
    
    uart_parser_send_ok("Write completed");
} 

// Parse GPIO read command: gpio.pb6.read
void parse_gpio_read(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid gpio.pb6.read format");
        return;
    }
    
    parser_gpio_read();
}

// Parse GPIO write command: gpio.pb6.write <value>
void parse_gpio_write(char* tokens[], int token_count) {
    if (token_count != 2) {
        uart_parser_send_error("Invalid gpio.pb6.write format");
        return;
    }
    
    uint32_t value = parse_number(tokens[1]);
    if (value > 1) {
        uart_parser_send_error("GPIO value must be 0 or 1");
        return;
    }
    
    parser_gpio_write(value);
}

// Parse GPIO MEMS enable command: gpio.mems.en <value>
void parse_gpio_mems_en(char* tokens[], int token_count) {
    if (token_count != 2) {
        uart_parser_send_error("Invalid gpio.mems.en format. Use: gpio.mems.en <0|1>");
        return;
    }
    
    uint32_t value = parse_number(tokens[1]);
    if (value > 1) {
        uart_parser_send_error("MEMS enable value must be 0 or 1");
        return;
    }
    
    GPIO_PinState state = (value == 1) ? GPIO_PIN_SET : GPIO_PIN_RESET;
    gpio_write_pb10(state);
    
    if (value == 1) {
        uart_parser_send_ok("MEMS enabled");
    } else {
        uart_parser_send_ok("MEMS disabled");
    }
}

// Main GPIO command processor
void parser_gpio_process(char* tokens[], int token_count) {
    if (token_count == 0) {
        return;
    }
    
    if (strcmp(tokens[0], "gpio.pb6.read") == 0) {
        parse_gpio_read(tokens, token_count);
    } else if (strcmp(tokens[0], "gpio.pb6.write") == 0) {
        parse_gpio_write(tokens, token_count);
    } else if (strcmp(tokens[0], "gpio.mems.en") == 0) {
        parse_gpio_mems_en(tokens, token_count);
    } else {
        uart_parser_send_error("Unknown GPIO command");
    }
} 