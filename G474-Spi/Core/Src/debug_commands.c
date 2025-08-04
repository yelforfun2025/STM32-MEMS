#include "debug_commands.h"
#include "uart_parser.h"
#include "main.h"
#include <string.h>
#include "core_cm4.h"
#include "stm32g4xx_hal.h"
#include "stm32g4xx_hal_gpio.h"

// External function declarations
extern void uart_parser_send_response(const char* response);
extern void uart_parser_send_ok(const char* data);
extern void uart_parser_send_error(const char* message);

// Helper function to send debug messages
static void debug_send(const char* message) {
    uart_parser_send_response(message);
}

// Pin definitions for debug testing - based on .ioc configuration
const char* debug_pin_names[DEBUG_PIN_COUNT] = {
    "PA0",  // ADC1_IN1
    "PA1",  // ADC1_IN2
    "PA5",  // SPI1_SCK
    "PA6",  // SPI1_MISO
    "PA7",  // SPI1_MOSI
    "PB6",  // GPIO_Output
    "PC0",  // ADC2_IN6
    "PC1"   // ADC2_IN7
};

GPIO_TypeDef* debug_pin_ports[DEBUG_PIN_COUNT] = {
    GPIOA, GPIOA, GPIOA, GPIOA, GPIOA,  // PA0, PA1, PA5, PA6, PA7
    GPIOB,                              // PB6
    GPIOC, GPIOC                        // PC0, PC1
};

uint16_t debug_pin_pins[DEBUG_PIN_COUNT] = {
    GPIO_PIN_0, GPIO_PIN_1, GPIO_PIN_5, GPIO_PIN_6, GPIO_PIN_7,  // PA0, PA1, PA5, PA6, PA7
    GPIO_PIN_6,                                                        // PB6
    GPIO_PIN_0, GPIO_PIN_1                                            // PC0, PC1
};

static uint8_t debug_mode_active = 0;

void debug_start(void) {
    debug_send("DEBUG: Starting pin test mode...\r\n");
    debug_send("All pins configured as GPIO output (except UART pins)\r\n");
    debug_send("Use 'debug.gpio.<PIN>' to toggle pins\r\n");
    debug_send("Use 'debug.stop' to reset MCU\r\n");
    debug_send("Note: PA2 (TX) and PA3 (RX) are excluded to maintain UART communication\r\n");
    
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
    debug_send("DEBUG: Pin test mode active\r\n");
}

void debug_stop(void) {
    debug_send("DEBUG: Resetting MCU...\r\n");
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
        debug_send("ERR: Debug mode not active. Use 'debug.start' first\r\n");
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
        debug_send("ERR: Pin '");
        debug_send(pin_name);
        debug_send("' not found in debug pin list\r\n");
        debug_send("Available pins: ");
        for (int i = 0; i < DEBUG_PIN_COUNT; i++) {
            debug_send(debug_pin_names[i]);
            if (i < DEBUG_PIN_COUNT - 1) debug_send(", ");
        }
        debug_send("\r\n");
        return;
    }
    
    // Toggle the pin
    GPIO_PinState current_state = HAL_GPIO_ReadPin(debug_pin_ports[pin_index], debug_pin_pins[pin_index]);
    GPIO_PinState new_state = (current_state == GPIO_PIN_SET) ? GPIO_PIN_RESET : GPIO_PIN_SET;
    HAL_GPIO_WritePin(debug_pin_ports[pin_index], debug_pin_pins[pin_index], new_state);
    
    debug_send("DEBUG: ");
    debug_send(pin_name);
    debug_send(" toggled to ");
    debug_send((new_state == GPIO_PIN_SET) ? "HIGH" : "LOW");
    debug_send("\r\n");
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
        debug_send("DEBUG: Available pins for testing:\r\n");
        for (int i = 0; i < DEBUG_PIN_COUNT; i++) {
            debug_send("  ");
            debug_send(debug_pin_names[i]);
            debug_send("\r\n");
        }
    } else if (strncmp(args, "status", 6) == 0) {
        // Command: debug.status - Show debug mode status
        debug_send("DEBUG: Mode is ");
        debug_send(debug_mode_active ? "ACTIVE" : "INACTIVE");
        debug_send("\r\n");
        if (debug_mode_active) {
            debug_send("All pins configured as GPIO output\r\n");
        }
    } else {
        debug_send("ERR: Unknown debug command. Available:\r\n");
        debug_send("  debug.start    - Turn all pins to GPIO output\r\n");
        debug_send("  debug.stop     - Reset the MCU\r\n");
        debug_send("  debug.gpio.<PIN> - Toggle specific pin\r\n");
        debug_send("  debug.list     - List available pins\r\n");
        debug_send("  debug.status   - Show debug mode status\r\n");
        debug_send("Example: debug.gpio.PA7\r\n");
    }
} 