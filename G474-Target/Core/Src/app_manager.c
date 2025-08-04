#include "app_manager.h"
#include "parser.h"
#include "adc_commands.h"
#include "dac_commands.h"
#include "pwm_commands.h"
#include "main.h"
#include "error_handler.h"
#include <string.h>
#include <stdio.h>

// ============================================================================
// Application Manager Implementation
// ============================================================================

static app_state_t app_state = APP_STATE_INIT;
static app_config_t app_config = {0};

// ============================================================================
// Private Functions
// ============================================================================

static app_error_t validate_config(const app_config_t *config) {
    if (config == NULL) {
        return APP_ERROR_INVALID_PARAM;
    }
    
    // Validate PWM frequency range
    if (config->pwm_frequency < PWM_MIN_FREQUENCY || 
        config->pwm_frequency > PWM_MAX_FREQUENCY) {
        return APP_ERROR_OUT_OF_RANGE;
    }
    
    // Validate PWM duty cycle range
    if (config->pwm_duty_cycle < PWM_MIN_DUTY || 
        config->pwm_duty_cycle > PWM_MAX_DUTY) {
        return APP_ERROR_OUT_OF_RANGE;
    }
    
    return APP_OK;
}

static void set_default_config(void) {
    app_config.adc_continuous_enabled = 0;
    app_config.dac_output_enabled = 0;
    app_config.pwm_output_enabled = 0;
    app_config.adc_sample_rate = 1000;  // 1kHz
    app_config.pwm_frequency = 1000;    // 1kHz
    app_config.pwm_duty_cycle = 50;     // 50%
}

// ============================================================================
// Public Functions
// ============================================================================

app_error_t app_init(void) {
    // Initialize error handler
    error_init();
    
    // Hardware is already initialized in main.c
    // No need to call hw_init_all() or hw_check_status()
    
    // Set default configuration
    set_default_config();
    
    // Initialize UART parser
    start_uart_parser();
    
    // Set application state
    app_set_state(APP_STATE_READY);
    
    // Send welcome message
    uart_send("STM32G474 Application Manager Ready\r\n");
    uart_send("Type 'help' for available commands\r\n");
    
    return APP_OK;
}

app_error_t app_deinit(void) {
    app_error_t result = APP_OK;
    
    // Stop all outputs
    app_stop_adc_monitoring();
    app_stop_dac_output();
    app_stop_pwm_output();
    
    // Hardware deinitialization is handled by HAL
    // No need to call hw_deinit_all()
    
    // Set application state
    app_set_state(APP_STATE_SHUTDOWN);
    
    return result;
}

app_error_t app_run(void) {
    if (app_state != APP_STATE_READY) {
        return APP_ERROR_NOT_INITIALIZED;
    }
    
    app_set_state(APP_STATE_RUNNING);
    return APP_OK;
}

app_error_t app_stop(void) {
    if (app_state == APP_STATE_RUNNING) {
        app_set_state(APP_STATE_READY);
    }
    return APP_OK;
}

// ============================================================================
// State Management
// ============================================================================

app_state_t app_get_state(void) {
    return app_state;
}

app_error_t app_set_state(app_state_t state) {
    app_state = state;
    return APP_OK;
}

const char* app_get_state_string(app_state_t state) {
    switch (state) {
        case APP_STATE_INIT:
            return "INIT";
        case APP_STATE_READY:
            return "READY";
        case APP_STATE_RUNNING:
            return "RUNNING";
        case APP_STATE_ERROR:
            return "ERROR";
        case APP_STATE_SHUTDOWN:
            return "SHUTDOWN";
        default:
            return "UNKNOWN";
    }
}

// ============================================================================
// Configuration Management
// ============================================================================

app_error_t app_get_config(app_config_t *config) {
    if (config == NULL) {
        return APP_ERROR_INVALID_PARAM;
    }
    
    memcpy(config, &app_config, sizeof(app_config_t));
    return APP_OK;
}

app_error_t app_set_config(const app_config_t *config) {
    app_error_t result = validate_config(config);
    if (result != APP_OK) {
        return result;
    }
    
    memcpy(&app_config, config, sizeof(app_config_t));
    return APP_OK;
}

app_error_t app_reset_config(void) {
    set_default_config();
    return APP_OK;
}

// ============================================================================
// Application Control
// ============================================================================

app_error_t app_start_adc_monitoring(void) {
    if (app_state != APP_STATE_RUNNING) {
        return APP_ERROR_NOT_INITIALIZED;
    }
    
    app_config.adc_continuous_enabled = 1;
    HAL_ADC_Start_IT(&hadc1);
    uart_send("ADC continuous monitoring started\r\n");
    
    return APP_OK;
}

app_error_t app_stop_adc_monitoring(void) {
    app_config.adc_continuous_enabled = 0;
    HAL_ADC_Stop_IT(&hadc1);
    uart_send("ADC continuous monitoring stopped\r\n");
    
    return APP_OK;
}

app_error_t app_start_dac_output(void) {
    if (app_state != APP_STATE_RUNNING) {
        return APP_ERROR_NOT_INITIALIZED;
    }
    
    app_config.dac_output_enabled = 1;
    DAC2->CR |= DAC_CR_EN1;  // Enable DAC channel 1
    uart_send("DAC output started\r\n");
    
    return APP_OK;
}

app_error_t app_stop_dac_output(void) {
    app_config.dac_output_enabled = 0;
    DAC2->CR &= ~DAC_CR_EN1;  // Disable DAC channel 1
    uart_send("DAC output stopped\r\n");
    
    return APP_OK;
}

app_error_t app_start_pwm_output(void) {
    if (app_state != APP_STATE_RUNNING) {
        return APP_ERROR_NOT_INITIALIZED;
    }
    
    app_config.pwm_output_enabled = 1;
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
    uart_send("PWM output started\r\n");
    
    return APP_OK;
}

app_error_t app_stop_pwm_output(void) {
    app_config.pwm_output_enabled = 0;
    HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);
    HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_2);
    uart_send("PWM output stopped\r\n");
    
    return APP_OK;
}

// ============================================================================
// Status Functions
// ============================================================================

app_error_t app_get_status_string(char *buffer, uint32_t buffer_size) {
    if (buffer == NULL || buffer_size == 0) {
        return APP_ERROR_INVALID_PARAM;
    }
    
    snprintf(buffer, buffer_size,
        "App State: %s\r\n"
        "ADC Continuous: %s\r\n"
        "DAC Output: %s\r\n"
        "PWM Output: %s\r\n",
        app_get_state_string(app_state),
        app_config.adc_continuous_enabled ? "ON" : "OFF",
        app_config.dac_output_enabled ? "ON" : "OFF",
        app_config.pwm_output_enabled ? "ON" : "OFF"
    );
    
    return APP_OK;
}

app_error_t app_health_check(void) {
    // Check application state
    if (app_state == APP_STATE_ERROR) {
        return APP_ERROR_HARDWARE;
    }
    
    return APP_OK;
} 