#include "parser_spi_commands.h"
#include "uart_parser.h"
#include "parser_spi.h"
#include <string.h>
#include <stdlib.h>

// Forward declaration
void parser_spi_picoamp_init(void);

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
void parse_spi_read(char* tokens[], int token_count) {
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
void parse_spi_write(char* tokens[], int token_count) {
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
void parse_spi_transfer(char* tokens[], int token_count) {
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

// Parse SPI sync toggle command: spi.sync.toggle <enable>
void parse_spi_sync_toggle(char* tokens[], int token_count) {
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
void parse_spi_test(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid spi.test format");
        return;
    }
    
    parser_spi_test();
}

// Parse SPI test stop command: spi.test.stop
void parse_spi_test_stop(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid spi.test.stop format");
        return;
    }
    
    parser_spi_test_stop();
}

// Parse SPI picoamp init command: spi.pico.init
void parse_spi_pico_init(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid spi.pico.init format");
        return;
    }
    
    parser_spi_picoamp_init();
}

// Parse DAC reset command: spi.dac.reset
void parse_dac_reset(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid spi.dac.reset format");
        return;
    }
    
    parser_spi_dac_reset();
}

// Parse DAC internal reference command: spi.dac.internal
void parse_dac_internal(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid spi.dac.internal format");
        return;
    }
    
    parser_spi_dac_internal_ref();
}

// Parse DAC all channels command: spi.dac.all
void parse_dac_all(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid spi.dac.all format");
        return;
    }
    
    parser_spi_dac_all_channels();
}

// Parse DAC software LDAC command: spi.dac.software
void parse_dac_software(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid spi.dac.software format");
        return;
    }
    
    parser_spi_dac_software_ldac();
}

// Parse DAC debug command: spi.dac.debug
void parse_dac_debug(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid spi.dac.debug format");
        return;
    }
    
    parser_spi_dac_debug();
}

// Parse DAC debug stop command: spi.dac.debug.stop
void parse_dac_debug_stop(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid spi.dac.debug.stop format");
        return;
    }
    
    parser_spi_dac_debug_stop();
}

// Main SPI command processor
void parser_spi_commands_process(char* tokens[], int token_count) {
    if (token_count == 0) {
        return;
    }
    
    if (strcmp(tokens[0], "spi.read") == 0) {
        parse_spi_read(tokens, token_count);
    } else if (strcmp(tokens[0], "spi.write") == 0) {
        parse_spi_write(tokens, token_count);
    } else if (strcmp(tokens[0], "spi.transfer") == 0) {
        parse_spi_transfer(tokens, token_count);
    } else if (strcmp(tokens[0], "spi.sync.toggle") == 0) {
        parse_spi_sync_toggle(tokens, token_count);
    } else if (strcmp(tokens[0], "spi.test") == 0) {
        parse_spi_test(tokens, token_count);
    } else if (strcmp(tokens[0], "spi.test.stop") == 0) {
        parse_spi_test_stop(tokens, token_count);
    } else if (strcmp(tokens[0], "spi.pico.init") == 0) {
        parse_spi_pico_init(tokens, token_count);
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
    } else {
        uart_parser_send_error("Unknown SPI command");
    }
} 