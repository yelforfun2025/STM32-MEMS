#ifndef PARSER_SPI_COMMANDS_H
#define PARSER_SPI_COMMANDS_H

#include <stdint.h>

// SPI command parser functions
void parser_spi_commands_process(char* tokens[], int token_count);

// Individual SPI command parsers
void parse_spi_read(char* tokens[], int token_count);
void parse_spi_write(char* tokens[], int token_count);
void parse_spi_transfer(char* tokens[], int token_count);
void parse_spi_sync_toggle(char* tokens[], int token_count);
void parse_spi_test(char* tokens[], int token_count);
void parse_spi_test_stop(char* tokens[], int token_count);

// Picoamp init command parser
void parse_spi_pico_init(char* tokens[], int token_count);

// DAC command parsers
void parse_dac_reset(char* tokens[], int token_count);
void parse_dac_internal(char* tokens[], int token_count);
void parse_dac_all(char* tokens[], int token_count);
void parse_dac_software(char* tokens[], int token_count);
void parse_dac_debug(char* tokens[], int token_count);
void parse_dac_debug_stop(char* tokens[], int token_count);

#endif // PARSER_SPI_COMMANDS_H 