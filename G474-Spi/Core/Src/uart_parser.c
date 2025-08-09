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

// Parse help command: help
static void parse_help(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid help format");
        return;
    }
    
         const char* help_text = "Available commands:\n"
                            "  echo <message> - Echo back the message\n"
                            "  help - Show this help\n"
                            "  debug.<subcommand> - Debug commands\n"
                            "  spi.read <length> - Read SPI data\n"
                            "  spi.write <data1> <data2> ... - Write SPI data\n"
                            "  spi.transfer <tx1> <tx2> ... <length> - SPI transfer\n"
                            "  spi.sync.toggle <0|1> - Toggle SPI CS pin for sync\n"
                            "  spi.test - Test SPI communication\n"
                            "  spi.test.stop - Stop SPI test execution\n"
                            "  gpio.pb6.read - Read GPIO PB6\n"
                            "  gpio.pb6.write <value> - Write GPIO PB6\n"
                            "  gpio.mems.en <0|1> - Enable/disable MEMS (PB10)\n"
                            "  pwm <number> - Set PWM frequency (base * 60)\n"
                            "  pwm.500 - Set PWM to 500Hz base (30kHz output)\n"
                            "  pwm.1k - Set PWM to 1kHz base (60kHz output)\n"
                            "  pwm.2k - Set PWM to 2kHz base (120kHz output)\n"
                            "  pwm.18k - Set PWM to 300Hz base (18kHz output)\n"
                            "  pwm.30k - Set PWM to 30kHz base (1.8MHz output)\n"
                            "  pwm.test - Test PWM channels\n"
                            "  spi.dac.reset - DAC reset\n"
                            "  spi.dac.init - Initialize picoamp DAC sequence\n"
                            "  spi.dac.internal - DAC internal reference\n"
                            "  spi.dac.all - DAC all channels\n"
                            "  spi.dac.software - DAC software LDAC\n"
                            "  spi.dac.debug - DAC debug (state-based)\n"
                            "  spi.dac.debug.stop - Stop DAC debug execution\n"
                            "  adc.read.adc1 - Read ADC1 (PA0, PA1, PC3, PB0)\n"
                            "  adc.read.all - Read all 4 ADC1 channels\n"
                            "Debug subcommands:\n"
                            "  debug.start - Start debug mode\n"
                            "  debug.stop - Reset MCU\n"
                            "  debug.gpio.<PIN> - Toggle GPIO pin\n"
                            "  debug.list - List available pins\n"
                            "  debug.status - Show debug status";
    
    uart_parser_send_response(help_text);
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
    } else if (strcmp(tokens[0], "help") == 0) {
        parse_help(tokens, token_count);
    } else if (strcmp(tokens[0], "reset") == 0) {
        uart_parser_reset();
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

// Reset UART parser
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