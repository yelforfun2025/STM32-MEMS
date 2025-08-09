#ifndef PARSER_GPIO_H
#define PARSER_GPIO_H

#include <stdint.h>

// GPIO parser functions
void parser_gpio_process(char* tokens[], int token_count);

// Individual GPIO command parsers
void parse_gpio_pb0_read(char* tokens[], int token_count);
void parse_gpio_pb0_write(char* tokens[], int token_count);
void parse_gpio_pb4_read(char* tokens[], int token_count);
void parse_gpio_pb4_write(char* tokens[], int token_count);

#endif // PARSER_GPIO_H
