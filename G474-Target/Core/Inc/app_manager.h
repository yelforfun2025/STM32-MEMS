#ifndef APP_MANAGER_H
#define APP_MANAGER_H

#include "app_config.h"
//#include "hardware_manager.h"
#include "error_handler.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// Application Manager
// ============================================================================

// Application state
typedef enum {
    APP_STATE_INIT,
    APP_STATE_READY,
    APP_STATE_RUNNING,
    APP_STATE_ERROR,
    APP_STATE_SHUTDOWN
} app_state_t;

// Application configuration
typedef struct {
    uint8_t adc_continuous_enabled;
    uint8_t dac_output_enabled;
    uint8_t pwm_output_enabled;
    uint32_t adc_sample_rate;
    uint32_t pwm_frequency;
    uint8_t pwm_duty_cycle;
} app_config_t;

// Function prototypes
app_error_t app_init(void);
app_error_t app_deinit(void);
app_error_t app_run(void);
app_error_t app_stop(void);

// State management
app_state_t app_get_state(void);
app_error_t app_set_state(app_state_t state);
const char* app_get_state_string(app_state_t state);

// Configuration management
app_error_t app_get_config(app_config_t *config);
app_error_t app_set_config(const app_config_t *config);
app_error_t app_reset_config(void);

// Application control
app_error_t app_start_adc_monitoring(void);
app_error_t app_stop_adc_monitoring(void);
app_error_t app_start_dac_output(void);
app_error_t app_stop_dac_output(void);
app_error_t app_start_pwm_output(void);
app_error_t app_stop_pwm_output(void);

// Status functions
app_error_t app_get_status_string(char *buffer, uint32_t buffer_size);
app_error_t app_health_check(void);

#ifdef __cplusplus
}
#endif

#endif // APP_MANAGER_H 
