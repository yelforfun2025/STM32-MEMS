#ifndef DEBUG_COMMANDS_H
#define DEBUG_COMMANDS_H

#include "main.h"

// Debug command functions
void handle_debug_command(const char *args);
void debug_start(void);
void debug_stop(void);
void debug_gpio_toggle(const char *pin_name);

// Pin definitions for debug testing
#define DEBUG_PIN_COUNT 16
extern const char* debug_pin_names[DEBUG_PIN_COUNT];
extern GPIO_TypeDef* debug_pin_ports[DEBUG_PIN_COUNT];
extern uint16_t debug_pin_pins[DEBUG_PIN_COUNT];

#endif // DEBUG_COMMANDS_H 