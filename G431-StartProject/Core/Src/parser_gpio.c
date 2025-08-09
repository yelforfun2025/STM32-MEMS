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

// Read PB0 state (SP1_SYNC)
GPIO_PinState gpio_read_pb0(void) {
    return HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0);
}

// Write to PB0 (SP1_SYNC)
void gpio_write_pb0(GPIO_PinState state) {
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, state);
}

// Read PB4 state (MEMS_EN)
GPIO_PinState gpio_read_pb4(void) {
    return HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_4);
}

// Write to PB4 (MEMS_EN)
void gpio_write_pb4(GPIO_PinState state) {
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, state);
}

// Parse GPIO PB0 read command: gpio.pb0.read
void parse_gpio_pb0_read(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid gpio.pb0.read format");
        return;
    }
    
    GPIO_PinState state = gpio_read_pb0();
    char response[16];
    
    snprintf(response, sizeof(response), "%d", (state == GPIO_PIN_SET) ? 1 : 0);
    uart_parser_send_ok(response);
}

// Parse GPIO PB0 write command: gpio.pb0.write <value>
void parse_gpio_pb0_write(char* tokens[], int token_count) {
    if (token_count != 2) {
        uart_parser_send_error("Invalid gpio.pb0.write format");
        return;
    }
    
    uint32_t value = parse_number(tokens[1]);
    if (value > 1) {
        uart_parser_send_error("GPIO value must be 0 or 1");
        return;
    }
    
    GPIO_PinState state = (value == 1) ? GPIO_PIN_SET : GPIO_PIN_RESET;
    gpio_write_pb0(state);
    
    uart_parser_send_ok("Write completed");
}

// Parse GPIO PB4 read command: gpio.pb4.read
void parse_gpio_pb4_read(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid gpio.pb4.read format");
        return;
    }
    
    GPIO_PinState state = gpio_read_pb4();
    char response[16];
    
    snprintf(response, sizeof(response), "%d", (state == GPIO_PIN_SET) ? 1 : 0);
    uart_parser_send_ok(response);
}

// Parse GPIO PB4 write command: gpio.pb4.write <value>
void parse_gpio_pb4_write(char* tokens[], int token_count) {
    if (token_count != 2) {
        uart_parser_send_error("Invalid gpio.pb4.write format");
        return;
    }
    
    uint32_t value = parse_number(tokens[1]);
    if (value > 1) {
        uart_parser_send_error("GPIO value must be 0 or 1");
        return;
    }
    
    GPIO_PinState state = (value == 1) ? GPIO_PIN_SET : GPIO_PIN_RESET;
    gpio_write_pb4(state);
    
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
    
    if (strcmp(tokens[0], "gpio.pb0.read") == 0) {
        parse_gpio_pb0_read(tokens, token_count);
    } else if (strcmp(tokens[0], "gpio.pb0.write") == 0) {
        parse_gpio_pb0_write(tokens, token_count);
    } else if (strcmp(tokens[0], "gpio.pb4.read") == 0) {
        parse_gpio_pb4_read(tokens, token_count);
    } else if (strcmp(tokens[0], "gpio.pb4.write") == 0) {
        parse_gpio_pb4_write(tokens, token_count);
    } else {
        uart_parser_send_error("Unknown GPIO command");
    }
}
