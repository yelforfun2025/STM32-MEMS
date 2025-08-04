#ifndef PARSER_GPIO_H
#define PARSER_GPIO_H

#include "main.h"
#include "uart_parser.h"

// GPIO parser function declarations
void parser_gpio_read(void);
void parser_gpio_write(uint32_t value);

// GPIO helper functions
GPIO_PinState gpio_read_pb6(void);
void gpio_write_pb6(GPIO_PinState state);

#endif // PARSER_GPIO_H 