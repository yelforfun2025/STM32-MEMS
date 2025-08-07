#ifndef PARSER_ADC_H
#define PARSER_ADC_H

#include <stdint.h>

// ADC parser functions
void parser_adc_process(char* tokens[], int token_count);

// Individual ADC command parsers
void parse_adc_read_adc1(char* tokens[], int token_count);
void parse_adc_read_all(char* tokens[], int token_count);

#endif // PARSER_ADC_H 