// pwm_commands.c
#include "pwm_commands.h"
#include "main.h"
#include "parser.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

// TIM3 handle (extern from main)
extern TIM_HandleTypeDef htim3;

// System clock frequency (170MHz)
#define SYSTEM_CLOCK_FREQ 170000000

// Frequency range limits
#define MIN_FREQ 3000      // 3kHz
#define MAX_FREQ 3000000   // 3MHz

// Current frequency tracking
static uint32_t current_freq = 0;
static uint32_t current_prescaler = 156;
static uint32_t current_period = 59;

// Calculate prescaler and period for given frequency
static int calculate_pwm_parameters(uint32_t freq, uint32_t *prescaler, uint32_t *period) {
    if (freq < MIN_FREQ || freq > MAX_FREQ) {
        return 0; // Invalid frequency
    }
    
    // Calculate period for 50% duty cycle
    uint32_t timer_freq = SYSTEM_CLOCK_FREQ;
    uint32_t period_val = timer_freq / freq;
    
    // Find optimal prescaler to keep period in reasonable range
    uint32_t prescaler_val = 1;
    while (period_val > 65535 && prescaler_val < 65536) {
        prescaler_val *= 2;
        period_val = timer_freq / (freq * prescaler_val);
    }
    
    if (period_val > 65535) {
        return 0; // Cannot achieve this frequency
    }
    
    *prescaler = prescaler_val - 1;
    *period = period_val - 1;
    return 1;
}

// Set PWM frequency for both channels
static int set_pwm_frequency(uint32_t freq) {
    uint32_t prescaler, period;
    
    if (!calculate_pwm_parameters(freq, &prescaler, &period)) {
        return 0;
    }
    
    // Stop PWM first
    HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);
    HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_2);
    
    // Update timer configuration
    __HAL_TIM_SET_PRESCALER(&htim3, prescaler);
    __HAL_TIM_SET_AUTORELOAD(&htim3, period);
    
    // Update tracking variables
    current_prescaler = prescaler;
    current_period = period;
    
    // Set 50% duty cycle (half of period)
    uint32_t pulse = (period + 1) / 2;
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, pulse);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, pulse);
    
    // Start PWM
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
    
    current_freq = freq;
    return 1;
}

void handle_pwm_command(const char *args) {
    if (strncmp(args, "freq.3k", 7) == 0) {
        // Command: pwm.freq.3k - Set to 3kHz
        if (set_pwm_frequency(3000)) {
            uart_send("PWM frequency set to 3kHz\r\n");
        } else {
            uart_send("ERR: Failed to set PWM frequency\r\n");
        }
        
    } else if (strncmp(args, "freq.30k", 8) == 0) {
        // Command: pwm.freq.30k - Set to 30kHz
        if (set_pwm_frequency(30000)) {
            uart_send("PWM frequency set to 30kHz\r\n");
        } else {
            uart_send("ERR: Failed to set PWM frequency\r\n");
        }
        
    } else if (strncmp(args, "freq.300k", 9) == 0) {
        // Command: pwm.freq.300k - Set to 300kHz
        if (set_pwm_frequency(300000)) {
            uart_send("PWM frequency set to 300kHz\r\n");
        } else {
            uart_send("ERR: Failed to set PWM frequency\r\n");
        }
        
    } else if (strncmp(args, "freq.3m", 7) == 0) {
        // Command: pwm.freq.3m - Set to 3MHz
        if (set_pwm_frequency(3000000)) {
            uart_send("PWM frequency set to 3MHz\r\n");
        } else {
            uart_send("ERR: Failed to set PWM frequency\r\n");
        }
        
    } else if (strncmp(args, "freq", 4) == 0) {
        // Command: pwm.freq <frequency> - Set PWM frequency
        const char *freq_str = args + 4;
        while (*freq_str == ' ') freq_str++; // Skip spaces
        
        uint32_t freq = (uint32_t)strtol(freq_str, NULL, 10);
        
        if (freq < MIN_FREQ || freq > MAX_FREQ) {
            uart_send_formatted("ERR: Frequency must be %lu-%lu Hz\r\n", MIN_FREQ, MAX_FREQ);
            return;
        }
        
        if (set_pwm_frequency(freq)) {
            uart_send_formatted("PWM frequency set to %lu Hz\r\n", freq);
        } else {
            uart_send("ERR: Failed to set PWM frequency\r\n");
        }
        
    } else if (strncmp(args, "start", 5) == 0) {
        // Command: pwm.start - Start PWM output
        HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
        HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
        uart_send("PWM started\r\n");
        
    } else if (strncmp(args, "stop", 4) == 0) {
        // Command: pwm.stop - Stop PWM output
        HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);
        HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_2);
        uart_send("PWM stopped\r\n");
        
    } else if (strncmp(args, "read", 4) == 0) {
        // Command: pwm.read - Read current PWM status
        uart_send_formatted("Current PWM frequency: %lu Hz\r\n", current_freq);
        uart_send_formatted("Timer prescaler: %lu\r\n", current_prescaler);
        uart_send_formatted("Timer period: %lu\r\n", current_period);
        uart_send_formatted("Duty cycle: 50%%\r\n");
        
    } else if (strncmp(args, "duty", 4) == 0) {
        // Command: pwm.duty <percentage> - Set duty cycle (1-99)
        const char *duty_str = args + 4;
        while (*duty_str == ' ') duty_str++; // Skip spaces
        
        uint32_t duty = (uint32_t)strtol(duty_str, NULL, 10);
        
        if (duty < 1 || duty > 99) {
            uart_send("ERR: Duty cycle must be 1-99%\r\n");
            return;
        }
        
        uint32_t pulse = (current_period + 1) * duty / 100;
        
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, pulse);
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, pulse);
        
        uart_send_formatted("Duty cycle set to %lu%%\r\n", duty);
        
    } else {
        uart_send("ERR: Unknown PWM command. Available: freq, freq.3k, freq.30k, freq.300k, freq.3m, start, stop, read, duty\r\n");
    }
} 