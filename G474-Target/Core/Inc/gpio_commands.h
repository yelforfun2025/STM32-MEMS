#ifndef GPIO_COMMANDS_H
#define GPIO_COMMANDS_H

#include "stm32g4xx_hal.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// GPIO pin definitions
#define MEMS_EN_PIN     GPIO_PIN_0
#define MEMS_EN_PORT    GPIOC
#define MEMS_EN_LABEL   "MEMS_EN"

// Function prototypes
void handle_gpio_command(const char *args);

// GPIO control functions
void gpio_mems_on(void);
void gpio_mems_off(void);
void gpio_mems_toggle(void);
void gpio_mems_status(void);

#ifdef __cplusplus
}
#endif

#endif // GPIO_COMMANDS_H 