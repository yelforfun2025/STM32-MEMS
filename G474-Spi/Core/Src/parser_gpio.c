#include "parser_gpio.h"
#include "stm32g4xx_hal.h"

// Read PB6 state
GPIO_PinState gpio_read_pb6(void) {
    return HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_6);
}

// Write to PB6
void gpio_write_pb6(GPIO_PinState state) {
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, state);
}

// Parse and execute GPIO read command
void parser_gpio_read(void) {
    GPIO_PinState state = gpio_read_pb6();
    char response[16];
    
    snprintf(response, sizeof(response), "%d", (state == GPIO_PIN_SET) ? 1 : 0);
    uart_parser_send_ok(response);
}

// Parse and execute GPIO write command
void parser_gpio_write(uint32_t value) {
    GPIO_PinState state = (value == 1) ? GPIO_PIN_SET : GPIO_PIN_RESET;
    gpio_write_pb6(state);
    
    uart_parser_send_ok("Write completed");
} 