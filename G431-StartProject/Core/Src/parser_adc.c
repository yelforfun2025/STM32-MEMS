#include "parser_adc.h"
#include "uart_parser.h"
#include "parser_spi.h"
#include <string.h>

// Parse ADC read ADC1 command: adc.read.adc1
void parse_adc_read_adc1(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid adc.read.adc1 format");
        return;
    }
    
    parser_adc_read_adc1();
}

// Parse ADC read all command: adc.read.all
void parse_adc_read_all(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid adc.read.all format");
        return;
    }
    
    parser_adc_read_all();
}

// Main ADC command processor
void parser_adc_process(char* tokens[], int token_count) {
    if (token_count == 0) {
        return;
    }
    
    if (strcmp(tokens[0], "adc.read.adc1") == 0) {
        parse_adc_read_adc1(tokens, token_count);
    } else if (strcmp(tokens[0], "adc.read.all") == 0) {
        parse_adc_read_all(tokens, token_count);
    } else {
        uart_parser_send_error("Unknown ADC command");
    }
}
