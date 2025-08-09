#include "parser_pwm.h"
#include "uart_parser.h"
#include "main.h"
#include <string.h>
#include <stdlib.h>

// External TIM1 handle
extern TIM_HandleTypeDef htim1;

// Convert string to number (decimal, hex, binary)
static uint32_t parse_number(const char* str) {
    if (strncmp(str, "0x", 2) == 0) {
        return strtoul(str, NULL, 16);
    } else if (strncmp(str, "0b", 2) == 0) {
        return strtoul(str + 2, NULL, 2);
    } else {
        return strtoul(str, NULL, 10);
    }
}

// Set PWM frequency (base frequency * 60)
void pwm_set_frequency(uint32_t base_freq) {
    uint32_t actual_freq = base_freq * 60;
    
    // Calculate timer parameters for desired frequency
    // System clock is 170MHz (from SystemClock_Config)
    // TIM1 clock = 170MHz
    // Frequency = TIM1_CLK / ((Prescaler + 1) * (Period + 1))
    
    uint32_t tim1_clk = 170000000; // 170MHz
    uint32_t prescaler = 0;
    uint32_t period = 0;
    
    // Calculate prescaler and period for the desired frequency
    uint32_t target_period = tim1_clk / actual_freq;
    
    if (target_period > 65535) {
        // Need prescaler
        prescaler = (target_period / 65535) - 1;
        period = (target_period / (prescaler + 1)) - 1;
    } else {
        prescaler = 0;
        period = target_period - 1;
    }
    
    // Configure TIM1
    __HAL_TIM_SET_PRESCALER(&htim1, prescaler);
    __HAL_TIM_SET_AUTORELOAD(&htim1, period);
    
    // Set duty cycle to 50%
    uint32_t pulse = (period + 1) / 2;
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, pulse);
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, pulse);
    
    // Generate update event to apply changes
    HAL_TIM_GenerateEvent(&htim1, TIM_EVENTSOURCE_UPDATE);
    
    // Ensure both channels are started
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);
    
    char response[128];
    snprintf(response, sizeof(response), "PWM frequency set to %lu Hz (base: %lu, prescaler: %lu, period: %lu)", 
             actual_freq, base_freq, prescaler, period);
    uart_parser_send_ok(response);
}

// Parse PWM frequency command: pwm <number>
void parse_pwm_set_frequency(char* tokens[], int token_count) {
    if (token_count != 2) {
        uart_parser_send_error("Invalid pwm format. Use: pwm <number>");
        return;
    }
    
    uint32_t base_freq = parse_number(tokens[1]);
    if (base_freq == 0 || base_freq > 1000000) {
        uart_parser_send_error("Invalid frequency value (1-1000000)");
        return;
    }
    
    pwm_set_frequency(base_freq);
}

// Parse PWM 500Hz command: pwm.500
void parse_pwm_500(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid pwm.500 format");
        return;
    }
    
    pwm_set_frequency(500);
}

// Parse PWM 1kHz command: pwm.1k
void parse_pwm_1k(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid pwm.1k format");
        return;
    }
    
    pwm_set_frequency(1000);
}

// Parse PWM 2kHz command: pwm.2k
void parse_pwm_2k(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid pwm.2k format");
        return;
    }
    
    pwm_set_frequency(2000);
}

// Parse PWM 18kHz command: pwm.18k
void parse_pwm_18k(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid pwm.18k format");
        return;
    }
    
    pwm_set_frequency(300); // 300 Hz base = 18kHz output
}

// Parse PWM 30kHz command: pwm.30k
void parse_pwm_30k(char* tokens[], int token_count) {
    if (token_count != 1) {
        uart_parser_send_error("Invalid pwm.30k format");
        return;
    }
    
    pwm_set_frequency(30000);
}

// Test PWM channels individually
void pwm_test_channels(void) {
    // Test PA8 (TIM1_CH1) - Set to high
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_SET);
    HAL_Delay(1000);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET);
    
    // Test PA9 (TIM1_CH2) - Set to high
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, GPIO_PIN_SET);
    HAL_Delay(1000);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, GPIO_PIN_RESET);
    
    uart_parser_send_ok("PWM channel test completed");
}

// Main PWM command processor
void parser_pwm_process(char* tokens[], int token_count) {
    if (token_count == 0) {
        return;
    }
    
    if (strcmp(tokens[0], "pwm") == 0) {
        parse_pwm_set_frequency(tokens, token_count);
    } else if (strcmp(tokens[0], "pwm.500") == 0) {
        parse_pwm_500(tokens, token_count);
    } else if (strcmp(tokens[0], "pwm.1k") == 0) {
        parse_pwm_1k(tokens, token_count);
    } else if (strcmp(tokens[0], "pwm.2k") == 0) {
        parse_pwm_2k(tokens, token_count);
    } else if (strcmp(tokens[0], "pwm.18k") == 0) {
        parse_pwm_18k(tokens, token_count);
    } else if (strcmp(tokens[0], "pwm.30k") == 0) {
        parse_pwm_30k(tokens, token_count);
    } else if (strcmp(tokens[0], "pwm.test") == 0) {
        pwm_test_channels();
    } else {
        uart_parser_send_error("Unknown PWM command");
    }
}
