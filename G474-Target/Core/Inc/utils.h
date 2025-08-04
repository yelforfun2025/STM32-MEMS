#ifndef UTILS_H
#define UTILS_H

#include "app_config.h"
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// Utility Functions
// ============================================================================

// String utilities
void utils_trim_spaces(char *str);
void utils_convert_to_lowercase(char *str);
int utils_strcasecmp(const char *s1, const char *s2);
bool utils_starts_with(const char *str, const char *prefix);
char* utils_strtok_r(char *str, const char *delim, char **saveptr);

// Number parsing utilities
uint8_t utils_parse_byte(const char *s);
uint16_t utils_parse_word(const char *s);
uint32_t utils_parse_dword(const char *s);
float utils_parse_float(const char *s);
int utils_parse_byte_list(const char *list_str, uint8_t *buf, int max_len);

// Validation utilities
bool utils_is_valid_adc_value(uint16_t value);
bool utils_is_valid_dac_value(uint16_t value);
bool utils_is_valid_pwm_frequency(uint32_t freq);
bool utils_is_valid_pwm_duty(uint8_t duty);
bool utils_is_valid_voltage(float voltage);

// Conversion utilities
float utils_adc_to_voltage(uint16_t adc_value);
uint16_t utils_voltage_to_adc(float voltage);
float utils_dac_to_voltage(uint16_t dac_value);
uint16_t utils_voltage_to_dac(float voltage);
uint32_t utils_calculate_pwm_period(uint32_t frequency);
uint32_t utils_calculate_pwm_pulse(uint32_t period, uint8_t duty_cycle);

// Time utilities
uint32_t utils_get_timestamp(void);
void utils_delay_ms(uint32_t ms);
bool utils_is_timeout(uint32_t start_time, uint32_t timeout_ms);

// Buffer utilities
void utils_clear_buffer(uint8_t *buffer, uint32_t size);
void utils_copy_buffer(uint8_t *dest, const uint8_t *src, uint32_t size);
bool utils_compare_buffer(const uint8_t *buf1, const uint8_t *buf2, uint32_t size);

#ifdef __cplusplus
}
#endif

#endif // UTILS_H 