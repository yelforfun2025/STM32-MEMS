#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#include "stm32g4xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// Application Configuration
// ============================================================================

// UART Configuration
#define UART_BAUDRATE          115200
#define UART_BUFFER_SIZE       128
#define UART_TIMEOUT_MS        1000

// ADC Configuration
#define ADC_RESOLUTION         12
#define ADC_REFERENCE_VOLTAGE  3.3f
#define ADC_MAX_VALUE          ((1 << ADC_RESOLUTION) - 1)
#define ADC_VOLTAGE_SCALE      (ADC_REFERENCE_VOLTAGE / ADC_MAX_VALUE)

// DAC Configuration
#define DAC_RESOLUTION         12
#define DAC_REFERENCE_VOLTAGE  3.3f
#define DAC_MAX_VALUE          ((1 << DAC_RESOLUTION) - 1)
#define DAC_VOLTAGE_SCALE      (DAC_REFERENCE_VOLTAGE / DAC_MAX_VALUE)

// PWM Configuration
#define PWM_MIN_FREQUENCY      6000    // 6kHz
#define PWM_MAX_FREQUENCY      3000000 // 3MHz
#define PWM_MIN_DUTY          1       // 1%
#define PWM_MAX_DUTY          99      // 99%

// I2C Configuration
#define I2C_TIMEOUT_MS        1000
#define I2C_MAX_DATA_LENGTH   256

// SPI Configuration
#define SPI_TIMEOUT_MS        1000
#define SPI_MAX_DATA_LENGTH   256

// Timer Configuration
#define TIMER_ADC_PERIOD      1000    // 1ms for ADC trigger
#define TIMER_PWM_FREQ        1000    // 1kHz default PWM frequency

// Error Codes
typedef enum {
    APP_OK = 0,
    APP_ERROR_INVALID_PARAM,
    APP_ERROR_TIMEOUT,
    APP_ERROR_HARDWARE,
    APP_ERROR_NOT_INITIALIZED,
    APP_ERROR_BUSY,
    APP_ERROR_OUT_OF_RANGE
} app_error_t;

// Status Codes
typedef enum {
    STATUS_IDLE = 0,
    STATUS_BUSY,
    STATUS_ERROR,
    STATUS_READY
} app_status_t;

#ifdef __cplusplus
}
#endif

#endif // APP_CONFIG_H 