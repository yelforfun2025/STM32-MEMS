#include "uart_parser.h"
#include "stm32g4xx_hal.h"
#include "parser_spi.h"
#include "parser_spi_commands.h"
#include "parser_adc.h"
#include "parser_gpio.h"
#include "parser_pwm.h"
#include "debug_commands.h"
#include <stdint.h>

extern UART_HandleTypeDef huart2;

// Buffer for UART reception
static char uart_rx_buffer[256];
static uint16_t uart_rx_index = 0;

// Parse echo command: echo <message>
static void parse_echo(char* tokens[], int token_count) {
    if (token_count < 2) {
        uart_parser_send_error("Invalid echo format");
        return;
    }
    
    // Reconstruct the original message (skip "echo" token)
    char message[128];
    strcpy(message, tokens[1]);
    for (int i = 2; i < token_count; i++) {
        strcat(message, " ");
        strcat(message, tokens[i]);
    }
    
    uart_parser_send_ok(message);
}

// Parse test command: test
static void parse_test(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid test format");
        return;
    }
    
    uart_parser_send_ok("UART test successful");
}

// Parse reset command: reset
static void parse_reset(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid reset format");
        return;
    }
    
    uart_parser_reset();
}

// Parse help command: help
static void parse_help(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid help format");
        return;
    }
    
    // Send simplified help text to prevent UART issues
    uart_parser_send_response("Available commands:");
    uart_parser_send_response("  echo <message> - Echo back the message");
    uart_parser_send_response("  test - Test UART communication");
    uart_parser_send_response("  reset - Reset UART parser state");
    uart_parser_send_response("  help - Show this help");
    uart_parser_send_response("  spi.read <length> - Read SPI data");
    uart_parser_send_response("  spi.write <data1> <data2> ... - Write SPI data");
    uart_parser_send_response("  gpio.pb0.read - Read GPIO PB0 (SP1_SYNC)");
    uart_parser_send_response("  gpio.pb4.read - Read GPIO PB4 (MEMS_EN)");
    uart_parser_send_response("  pwm <number> - Set PWM frequency");
    uart_parser_send_response("  adc.read.all - Read all ADC channels");
    uart_parser_send_response("  debug.start - Start debug mode");
    uart_parser_send_response("  debug.stop - Reset MCU");
}

// Parse debug command: debug.<subcommand>
static void parse_debug(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid debug format. Use: debug.<subcommand>");
        return;
    }
    
    // Extract subcommand from "debug.subcommand" format
    char* subcommand = strchr(tokens[0], '.');
    if (subcommand == NULL) {
        uart_parser_send_error("Invalid debug format. Use: debug.<subcommand>");
        return;
    }
    
    subcommand++; // Skip the dot
    handle_debug_command(subcommand);
}

// Main command parser
void uart_parser_process(char* command_str) {
    char* tokens[16];  // Max 16 tokens
    int token_count = 0;
    
    // Split command into tokens
    char* token = strtok(command_str, " ");
    while (token != NULL && token_count < 16) {
        tokens[token_count++] = token;
        token = strtok(NULL, " ");
    }
    
    if (token_count == 0) {
        return;
    }
    
    // Parse command type
    if (strcmp(tokens[0], "echo") == 0) {
        parse_echo(tokens, token_count);
    } else if (strcmp(tokens[0], "test") == 0) {
        parse_test(tokens, token_count);
    } else if (strcmp(tokens[0], "reset") == 0) {
        parse_reset(tokens, token_count);
    } else if (strcmp(tokens[0], "help") == 0) {
        parse_help(tokens, token_count);
    } else if (strncmp(tokens[0], "debug.", 6) == 0) {
        parse_debug(tokens, token_count);
    } else if (strncmp(tokens[0], "spi.", 4) == 0) {
        // Route SPI commands to SPI parser
        parser_spi_commands_process(tokens, token_count);
    } else if (strncmp(tokens[0], "adc.", 4) == 0) {
        // Route ADC commands to ADC parser
        parser_adc_process(tokens, token_count);
    } else if (strncmp(tokens[0], "gpio.", 5) == 0) {
        // Route GPIO commands to GPIO parser
        parser_gpio_process(tokens, token_count);
    } else if (strncmp(tokens[0], "pwm", 3) == 0) {
        // Route PWM commands to PWM parser
        parser_pwm_process(tokens, token_count);
    } else {
        uart_parser_send_error("Unknown command");
    }
}

// Send response via UART
void uart_parser_send_response(const char* response) {
    HAL_UART_Transmit(&huart2, (uint8_t*)response, strlen(response), 1000);
    HAL_UART_Transmit(&huart2, (uint8_t*)"\r\n", 2, 1000);
}

// Send OK response
void uart_parser_send_ok(const char* data) {
    char response[128];
    snprintf(response, sizeof(response), "OK: %s", data);
    uart_parser_send_response(response);
}

// Send error response
void uart_parser_send_error(const char* message) {
    char response[128];
    snprintf(response, sizeof(response), "ERROR: %s", message);
    uart_parser_send_response(response);
}

// Initialize UART parser
void uart_parser_init(void) {
    uart_rx_index = 0;
    memset(uart_rx_buffer, 0, sizeof(uart_rx_buffer));
}

// Reset UART parser state (call this when connection is re-established)
void uart_parser_reset(void) {
    uart_rx_index = 0;
    memset(uart_rx_buffer, 0, sizeof(uart_rx_buffer));
    // Send a connection message
    uart_parser_send_response("UART connection ready");
}

// UART receive callback (call this from HAL_UART_RxCpltCallback)
void uart_parser_rx_callback(uint8_t data) {
    // Clear buffer if we receive a carriage return/line feed on an empty buffer
    // This indicates a fresh connection or terminal reset
    if ((data == '\r' || data == '\n') && uart_rx_index == 0) {
        return; // Ignore empty lines, just restart reception
    }
    
    if (data == '\r' || data == '\n') {
        if (uart_rx_index > 0) {
            uart_rx_buffer[uart_rx_index] = '\0';
            uart_parser_process(uart_rx_buffer);
            uart_rx_index = 0;
        }
    } else if (uart_rx_index < sizeof(uart_rx_buffer) - 1) {
        uart_rx_buffer[uart_rx_index++] = data;
    }
}
