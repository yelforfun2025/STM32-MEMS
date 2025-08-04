#include "gpio_commands.h"
#include "parser.h"
#include "utils.h"
#include "main.h"
#include <string.h>

// ============================================================================
// GPIO Commands Implementation
// ============================================================================

void handle_gpio_command(const char *args) {
    if (args == NULL || strlen(args) == 0) {
        uart_send("ERR: Missing GPIO command\r\n");
        uart_send("Usage: gpio.mems.on, gpio.mems.off, gpio.mems.toggle, gpio.mems.status\r\n");
        return;
    }

    // Remove leading spaces
    while (*args == ' ') args++;

    if (utils_strcasecmp(args, "mems.on") == 0) {
        gpio_mems_on();
    } else if (utils_strcasecmp(args, "mems.off") == 0) {
        gpio_mems_off();
    } else if (utils_strcasecmp(args, "mems.toggle") == 0) {
        gpio_mems_toggle();
    } else if (utils_strcasecmp(args, "mems.status") == 0) {
        gpio_mems_status();
    } else {
        uart_send("ERR: Unknown GPIO command: ");
        uart_send((char*)args);
        uart_send("\r\n");
        uart_send("Available commands: mems.on, mems.off, mems.toggle, mems.status\r\n");
    }
}

// ============================================================================
// GPIO Control Functions
// ============================================================================

void gpio_mems_on(void) {
    HAL_GPIO_WritePin(MEMS_EN_PORT, MEMS_EN_PIN, GPIO_PIN_SET);
    uart_send("MEMS_EN: ON\r\n");
}

void gpio_mems_off(void) {
    HAL_GPIO_WritePin(MEMS_EN_PORT, MEMS_EN_PIN, GPIO_PIN_RESET);
    uart_send("MEMS_EN: OFF\r\n");
}

void gpio_mems_toggle(void) {
    HAL_GPIO_TogglePin(MEMS_EN_PORT, MEMS_EN_PIN);
    GPIO_PinState state = HAL_GPIO_ReadPin(MEMS_EN_PORT, MEMS_EN_PIN);
    if (state == GPIO_PIN_SET) {
        uart_send("MEMS_EN: ON (toggled)\r\n");
    } else {
        uart_send("MEMS_EN: OFF (toggled)\r\n");
    }
}

void gpio_mems_status(void) {
    GPIO_PinState state = HAL_GPIO_ReadPin(MEMS_EN_PORT, MEMS_EN_PIN);
    uart_send("MEMS_EN Status: ");
    if (state == GPIO_PIN_SET) {
        uart_send("ON\r\n");
    } else {
        uart_send("OFF\r\n");
    }
} 