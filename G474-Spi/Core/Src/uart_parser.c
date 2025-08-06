#include "uart_parser.h"
#include "stm32g4xx_hal.h"
#include "parser_spi.h"
#include "debug_commands.h"
#include <stdint.h>

extern UART_HandleTypeDef huart2;

// Buffer for UART reception
static char uart_rx_buffer[256];
static uint16_t uart_rx_index = 0;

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

// Parse SPI read command: spi.read <length>
static void parse_spi_read(char* tokens[], int token_count) {
    if (token_count != 2) {
        uart_parser_send_error("Invalid spi.read format");
        return;
    }
    
    uint32_t length = parse_number(tokens[1]);
    
    if (length > 32) {
        uart_parser_send_error("Length too large (max 32)");
        return;
    }
    
    parser_spi_read(length);
}

// Parse SPI write command: spi.write <data1> <data2> ...
static void parse_spi_write(char* tokens[], int token_count) {
    if (token_count < 2) {
        uart_parser_send_error("Invalid spi.write format");
        return;
    }
    
    uint8_t data[32];
    uint8_t data_count = 0;
    
    // Parse data bytes
    for (int i = 1; i < token_count && data_count < 32; i++) {
        data[data_count++] = (uint8_t)parse_number(tokens[i]);
    }
    
    parser_spi_write(data, data_count);
}

// Parse SPI transfer command: spi.transfer <tx1> <tx2> ... <length>
static void parse_spi_transfer(char* tokens[], int token_count) {
    if (token_count < 3) {
        uart_parser_send_error("Invalid spi.transfer format");
        return;
    }
    
    // Last token is the length
    uint32_t length = parse_number(tokens[token_count - 1]);
    if (length > 32) {
        uart_parser_send_error("Length too large (max 32)");
        return;
    }
    
    // Parse transmit data (all tokens except the last one)
    uint8_t tx_data[32];
    uint8_t rx_data[32];
    uint8_t data_count = 0;
    
    for (int i = 1; i < token_count - 1 && data_count < 32; i++) {
        tx_data[data_count++] = (uint8_t)parse_number(tokens[i]);
    }
    
    // If not enough transmit data, pad with zeros
    while (data_count < length) {
        tx_data[data_count++] = 0;
    }
    
    parser_spi_transfer(tx_data, rx_data, length);
}

// Parse GPIO read command: gpio.pb6.read
static void parse_gpio_read(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid gpio.pb6.read format");
        return;
    }
    
    parser_gpio_read();
}

// Parse GPIO write command: gpio.pb6.write <value>
static void parse_gpio_write(char* tokens[], int token_count) {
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

// Parse DAC reset command: spi.dac.reset
static void parse_dac_reset(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid spi.dac.reset format");
        return;
    }
    
    parser_spi_dac_reset();
}

// Parse DAC internal reference command: spi.dac.internal
static void parse_dac_internal(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid spi.dac.internal format");
        return;
    }
    
    parser_spi_dac_internal_ref();
}

// Parse DAC all channels command: spi.dac.all
static void parse_dac_all(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid spi.dac.all format");
        return;
    }
    
    parser_spi_dac_all_channels();
}

// Parse DAC software LDAC command: spi.dac.software
static void parse_dac_software(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid spi.dac.software format");
        return;
    }
    
    parser_spi_dac_software_ldac();
}

// Parse DAC debug command: spi.dac.debug
static void parse_dac_debug(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid spi.dac.debug format");
        return;
    }
    
    parser_spi_dac_debug();
}

// Parse DAC debug stop command: spi.dac.debug.stop
static void parse_dac_debug_stop(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid spi.dac.debug.stop format");
        return;
    }
    
    parser_spi_dac_debug_stop();
}

// Parse SPI sync toggle command: spi.sync.toggle <enable>
static void parse_spi_sync_toggle(char* tokens[], int token_count) {
    if (token_count != 2) {
        uart_parser_send_error("Invalid spi.sync.toggle format. Use: spi.sync.toggle <0|1>");
        return;
    }
    
    uint8_t enable = (uint8_t)parse_number(tokens[1]);
    if (enable > 1) {
        uart_parser_send_error("Enable value must be 0 or 1");
        return;
    }
    
    parser_spi_sync_toggle(enable);
}

// Parse SPI test command: spi.test
static void parse_spi_test(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid spi.test format");
        return;
    }
    
    parser_spi_test();
}

// Parse SPI test stop command: spi.test.stop
static void parse_spi_test_stop(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid spi.test.stop format");
        return;
    }
    
    parser_spi_test_stop();
}

// Parse ADC read ADC1 command: adc.read.adc1
static void parse_adc_read_adc1(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid adc.read.adc1 format");
        return;
    }
    
    parser_adc_read_adc1();
}

// Parse ADC read ADC2 command: adc.read.adc2
static void parse_adc_read_adc2(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid adc.read.adc2 format");
        return;
    }
    
    parser_adc_read_adc2();
}

// Parse ADC read all command: adc.read.all
static void parse_adc_read_all(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid adc.read.all format");
        return;
    }
    
    parser_adc_read_all();
}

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
                           "  spi.dac.reset - DAC reset\n"
                           "  spi.dac.internal - DAC internal reference\n"
                           "  spi.dac.all - DAC all channels\n"
                           "  spi.dac.software - DAC software LDAC\n"
                           "  spi.dac.debug - DAC debug (state-based)\n"
                           "  spi.dac.debug.stop - Stop DAC debug execution\n"
                           "  adc.read.adc1 - Read ADC1 (PA0)\n"
                           "  adc.read.adc2 - Read ADC2 (PC0)\n"
                           "  adc.read.all - Read all ADC channels\n"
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
    } else if (strncmp(tokens[0], "debug.", 6) == 0) {
        parse_debug(tokens, token_count);
    } else if (strcmp(tokens[0], "spi.read") == 0) {
        parse_spi_read(tokens, token_count);
    } else if (strcmp(tokens[0], "spi.write") == 0) {
        parse_spi_write(tokens, token_count);
    } else if (strcmp(tokens[0], "spi.transfer") == 0) {
        parse_spi_transfer(tokens, token_count);
    } else if (strcmp(tokens[0], "spi.dac.reset") == 0) {
        parse_dac_reset(tokens, token_count);
    } else if (strcmp(tokens[0], "spi.dac.internal") == 0) {
        parse_dac_internal(tokens, token_count);
    } else if (strcmp(tokens[0], "spi.dac.all") == 0) {
        parse_dac_all(tokens, token_count);
    } else if (strcmp(tokens[0], "spi.dac.software") == 0) {
        parse_dac_software(tokens, token_count);
    } else if (strcmp(tokens[0], "spi.dac.debug") == 0) {
        parse_dac_debug(tokens, token_count);
    } else if (strcmp(tokens[0], "spi.dac.debug.stop") == 0) {
        parse_dac_debug_stop(tokens, token_count);
    } else if (strcmp(tokens[0], "spi.sync.toggle") == 0) {
        parse_spi_sync_toggle(tokens, token_count);
    } else if (strcmp(tokens[0], "spi.test") == 0) {
        parse_spi_test(tokens, token_count);
    } else if (strcmp(tokens[0], "spi.test.stop") == 0) {
        parse_spi_test_stop(tokens, token_count);
    } else if (strcmp(tokens[0], "adc.read.adc1") == 0) {
        parse_adc_read_adc1(tokens, token_count);
    } else if (strcmp(tokens[0], "adc.read.adc2") == 0) {
        parse_adc_read_adc2(tokens, token_count);
    } else if (strcmp(tokens[0], "adc.read.all") == 0) {
        parse_adc_read_all(tokens, token_count);
    } else if (strcmp(tokens[0], "gpio.pb6.read") == 0) {
        parse_gpio_read(tokens, token_count);
    } else if (strcmp(tokens[0], "gpio.pb6.write") == 0) {
        parse_gpio_write(tokens, token_count);
    } else {
        uart_parser_send_error("Unknown command");
    }
}

// Send response via UART
void uart_parser_send_response(const char* response) {
    HAL_StatusTypeDef status1 = HAL_UART_Transmit(&huart2, (uint8_t*)response, strlen(response), 1000);
    HAL_StatusTypeDef status2 = HAL_UART_Transmit(&huart2, (uint8_t*)"\r\n", 2, 1000);
    
    // Debug: Check if transmission failed
    if (status1 != HAL_OK || status2 != HAL_OK) {
        // If transmission fails, try to send error message
        const char* error_msg = "UART TX ERROR\r\n";
        HAL_UART_Transmit(&huart2, (uint8_t*)error_msg, strlen(error_msg), 1000);
    }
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

// UART receive callback (call this from HAL_UART_RxCpltCallback)
void uart_parser_rx_callback(uint8_t data) {
    // Debug: Show what we received
    char debug_msg[64];
    snprintf(debug_msg, sizeof(debug_msg), "Parser RX: 0x%02X '%c', index=%d", data, data, uart_rx_index);
    uart_parser_send_response(debug_msg);
    
    if (data == '\r' || data == '\n') {
        if (uart_rx_index > 0) {
            uart_rx_buffer[uart_rx_index] = '\0';
            uart_parser_send_response("Processing command...");
            uart_parser_process(uart_rx_buffer);
            uart_rx_index = 0;
        }
    } else if (uart_rx_index < sizeof(uart_rx_buffer) - 1) {
        uart_rx_buffer[uart_rx_index++] = data;
    }
} 