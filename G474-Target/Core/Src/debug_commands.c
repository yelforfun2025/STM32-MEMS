#include "debug_commands.h"
#include "parser.h"
#include "main.h"
#include <string.h>
#include "core_cm4.h"

// Pin definitions for debug testing - excluding UART pins (PA2, PA3) to avoid breaking communication
const char* debug_pin_names[DEBUG_PIN_COUNT] = {
    "PA0",  // ADC1_IN1
    "PA1",  // ADC1_IN2
    "PA4",  // SPI1_CS
    "PA5",  // LD2 (Green LED)
    "PA6",  // DAC2_OUT1
    "PA7",  // SPI1_MOSI
    "PA15", // I2C1_SCL
    "PB0",  // TIM3_CH3
    "PB1",  // TIM3_CH4
    "PB3",  // SPI1_SCK
    "PB4",  // SPI1_MISO
    "PB5",  // SPI1_MOSI
    "PB7",  // I2C1_SDA
    "PC0",  // MEMS_EN
    "PC6",  // TIM3_CH1 (PWM1)
    "PC7"   // TIM3_CH2 (PWM2)
};

GPIO_TypeDef* debug_pin_ports[DEBUG_PIN_COUNT] = {
    GPIOA, GPIOA, GPIOA, GPIOA, GPIOA, GPIOA,  // PA0, PA1, PA4-PA7, PA15
    GPIOB, GPIOB, GPIOB, GPIOB, GPIOB, GPIOB,  // PB0, PB1, PB3, PB4, PB5, PB7
    GPIOC, GPIOC, GPIOC                        // PC0, PC6, PC7
};

uint16_t debug_pin_pins[DEBUG_PIN_COUNT] = {
    GPIO_PIN_0, GPIO_PIN_1, GPIO_PIN_4, GPIO_PIN_5, GPIO_PIN_6, GPIO_PIN_7,  // PA0, PA1, PA4-PA7
    GPIO_PIN_15,                                                                // PA15
    GPIO_PIN_0, GPIO_PIN_1, GPIO_PIN_3, GPIO_PIN_4, GPIO_PIN_5, GPIO_PIN_7,  // PB0, PB1, PB3-PB5, PB7
    GPIO_PIN_0, GPIO_PIN_6, GPIO_PIN_7                                        // PC0, PC6, PC7
};

static uint8_t debug_mode_active = 0;

void debug_start(void) {
    uart_send("DEBUG: Starting pin test mode...\r\n");
    uart_send("All pins configured as GPIO output (except UART pins)\r\n");
    uart_send("Use 'debug.gpio.<PIN>' to toggle pins\r\n");
    uart_send("Use 'debug.stop' to reset MCU\r\n");
    uart_send("Note: PA2 (TX) and PA3 (RX) are excluded to maintain UART communication\r\n");
    
    // Configure all debug pins as GPIO output
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    
    for (int i = 0; i < DEBUG_PIN_COUNT; i++) {
        GPIO_InitStruct.Pin = debug_pin_pins[i];
        HAL_GPIO_Init(debug_pin_ports[i], &GPIO_InitStruct);
        // Set all pins low initially
        HAL_GPIO_WritePin(debug_pin_ports[i], debug_pin_pins[i], GPIO_PIN_RESET);
    }
    
    debug_mode_active = 1;
    uart_send("DEBUG: Pin test mode active\r\n");
}

void debug_stop(void) {
    uart_send("DEBUG: Resetting MCU...\r\n");
    HAL_Delay(200); // Give more time for message to be sent
    
    // Disable interrupts
    __disable_irq();
    
    // Use direct NVIC reset
    NVIC_SystemReset();
    
    // If we get here, something is wrong
    while(1) {
        // Infinite loop as fallback
    }
}

void debug_gpio_toggle(const char *pin_name) {
    if (!debug_mode_active) {
        uart_send("ERR: Debug mode not active. Use 'debug.start' first\r\n");
        return;
    }
    
    // Find the pin in our debug pin list (case-insensitive)
    int pin_index = -1;
    for (int i = 0; i < DEBUG_PIN_COUNT; i++) {
        if (strcasecmp(pin_name, debug_pin_names[i]) == 0) {
            pin_index = i;
            break;
        }
    }
    
    if (pin_index == -1) {
        uart_send("ERR: Pin '");
        uart_send(pin_name);
        uart_send("' not found in debug pin list\r\n");
        uart_send("Available pins: ");
        for (int i = 0; i < DEBUG_PIN_COUNT; i++) {
            uart_send(debug_pin_names[i]);
            if (i < DEBUG_PIN_COUNT - 1) uart_send(", ");
        }
        uart_send("\r\n");
        return;
    }
    
    // Toggle the pin
    GPIO_PinState current_state = HAL_GPIO_ReadPin(debug_pin_ports[pin_index], debug_pin_pins[pin_index]);
    GPIO_PinState new_state = (current_state == GPIO_PIN_SET) ? GPIO_PIN_RESET : GPIO_PIN_SET;
    HAL_GPIO_WritePin(debug_pin_ports[pin_index], debug_pin_pins[pin_index], new_state);
    
    uart_send("DEBUG: ");
    uart_send(pin_name);
    uart_send(" toggled to ");
    uart_send((new_state == GPIO_PIN_SET) ? "HIGH" : "LOW");
    uart_send("\r\n");
}

void handle_debug_command(const char *args) {
    if (strncmp(args, "start", 5) == 0) {
        // Command: debug.start - Turn all pins to GPIO output
        debug_start();
    } else if (strncmp(args, "stop", 4) == 0) {
        // Command: debug.stop - Reset the MCU
        debug_stop();
    } else if (strncmp(args, "gpio.", 5) == 0) {
        // Command: debug.gpio.<PIN> - Toggle specific pin
        const char *pin_name = args + 5; // Skip "gpio."
        debug_gpio_toggle(pin_name);
    } else if (strncmp(args, "list", 4) == 0) {
        // Command: debug.list - List all available debug pins
        uart_send("DEBUG: Available pins for testing:\r\n");
        for (int i = 0; i < DEBUG_PIN_COUNT; i++) {
            uart_send("  ");
            uart_send(debug_pin_names[i]);
            uart_send("\r\n");
        }
    } else if (strncmp(args, "status", 6) == 0) {
        // Command: debug.status - Show debug mode status
        uart_send("DEBUG: Mode is ");
        uart_send(debug_mode_active ? "ACTIVE" : "INACTIVE");
        uart_send("\r\n");
        if (debug_mode_active) {
            uart_send("All pins configured as GPIO output\r\n");
        }
    } else {
        uart_send("ERR: Unknown debug command. Available:\r\n");
        uart_send("  debug.start    - Turn all pins to GPIO output\r\n");
        uart_send("  debug.stop     - Reset the MCU\r\n");
        uart_send("  debug.gpio.<PIN> - Toggle specific pin\r\n");
        uart_send("  debug.list     - List available pins\r\n");
        uart_send("  debug.status   - Show debug mode status\r\n");
        uart_send("Example: debug.gpio.PA7\r\n");
    }
} 