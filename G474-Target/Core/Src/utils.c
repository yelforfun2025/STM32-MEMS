#include "utils.h"
#include "stm32g4xx_hal.h"
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

// ============================================================================
// String Utilities
// ============================================================================

void utils_trim_spaces(char *str) {
    if (str == NULL) return;
    
    // Remove leading spaces
    char *start = str;
    while (isspace((unsigned char)*start)) start++;

    // If the string is all spaces
    if (*start == 0) {
        *str = 0;
        return;
    }

    // Remove trailing spaces
    char *end = start + strlen(start) - 1;
    while (end > start && isspace((unsigned char)*end)) end--;
    *(end + 1) = 0;

    // Shift the trimmed string to the beginning
    if (start != str) {
        memmove(str, start, strlen(start) + 1);
    }
}

void utils_convert_to_lowercase(char *str) {
    if (str == NULL) return;
    
    for (char *p = str; *p; p++) {
        *p = tolower((unsigned char)*p);
    }
}

int utils_strcasecmp(const char *s1, const char *s2) {
    while (*s1 && *s2) {
        int c1 = tolower((unsigned char)*s1);
        int c2 = tolower((unsigned char)*s2);
        if (c1 != c2) return c1 - c2;
        s1++;
        s2++;
    }
    return tolower((unsigned char)*s1) - tolower((unsigned char)*s2);
}

bool utils_starts_with(const char *str, const char *prefix) {
    if (str == NULL || prefix == NULL) return false;
    
    while (*prefix) {
        if (*str != *prefix) return false;
        str++;
        prefix++;
    }
    return true;
}

char* utils_strtok_r(char *str, const char *delim, char **saveptr) {
    if (str == NULL) {
        str = *saveptr;
        if (str == NULL) return NULL;
    }
    
    // Skip leading delimiters
    str += strspn(str, delim);
    if (*str == '\0') {
        *saveptr = NULL;
        return NULL;
    }
    
    // Find end of token
    char *end = str + strcspn(str, delim);
    if (*end == '\0') {
        *saveptr = NULL;
    } else {
        *end = '\0';
        *saveptr = end + 1;
    }
    
    return str;
}

// ============================================================================
// Number Parsing Utilities
// ============================================================================

uint8_t utils_parse_byte(const char *s) {
    if (s == NULL) return 0;
    
    if (strstr(s, "0x") == s || strstr(s, "0X") == s) {
        return (uint8_t)strtol(s, NULL, 16);
    }
    if (*s == '0' && isdigit((unsigned char)*(s + 1))) {
        return (uint8_t)strtol(s, NULL, 8);
    }
    return (uint8_t)strtol(s, NULL, 10);
}

uint16_t utils_parse_word(const char *s) {
    if (s == NULL) return 0;
    
    if (strstr(s, "0x") == s || strstr(s, "0X") == s) {
        return (uint16_t)strtol(s, NULL, 16);
    }
    if (*s == '0' && isdigit((unsigned char)*(s + 1))) {
        return (uint16_t)strtol(s, NULL, 8);
    }
    return (uint16_t)strtol(s, NULL, 10);
}

uint32_t utils_parse_dword(const char *s) {
    if (s == NULL) return 0;
    
    if (strstr(s, "0x") == s || strstr(s, "0X") == s) {
        return (uint32_t)strtol(s, NULL, 16);
    }
    if (*s == '0' && isdigit((unsigned char)*(s + 1))) {
        return (uint32_t)strtol(s, NULL, 8);
    }
    return (uint32_t)strtol(s, NULL, 10);
}

float utils_parse_float(const char *s) {
    if (s == NULL) return 0.0f;
    return (float)atof(s);
}

int utils_parse_byte_list(const char *list_str, uint8_t *buf, int max_len) {
    if (list_str == NULL || buf == NULL || max_len <= 0) return 0;
    
    char input_copy[256];
    strncpy(input_copy, list_str, sizeof(input_copy) - 1);
    input_copy[sizeof(input_copy) - 1] = 0;
    
    char *token = strtok(input_copy, ",");
    int count = 0;
    
    while (token && count < max_len) {
        utils_trim_spaces(token);
        buf[count++] = utils_parse_byte(token);
        token = strtok(NULL, ",");
    }
    
    return count;
}

// ============================================================================
// Validation Utilities
// ============================================================================

bool utils_is_valid_adc_value(uint16_t value) {
    return value <= ADC_MAX_VALUE;
}

bool utils_is_valid_dac_value(uint16_t value) {
    return value <= DAC_MAX_VALUE;
}

bool utils_is_valid_pwm_frequency(uint32_t freq) {
    return freq >= PWM_MIN_FREQUENCY && freq <= PWM_MAX_FREQUENCY;
}

bool utils_is_valid_pwm_duty(uint8_t duty) {
    return duty >= PWM_MIN_DUTY && duty <= PWM_MAX_DUTY;
}

bool utils_is_valid_voltage(float voltage) {
    return voltage >= 0.0f && voltage <= ADC_REFERENCE_VOLTAGE;
}

// ============================================================================
// Conversion Utilities
// ============================================================================

float utils_adc_to_voltage(uint16_t adc_value) {
    return (float)adc_value * ADC_VOLTAGE_SCALE;
}

uint16_t utils_voltage_to_adc(float voltage) {
    if (voltage < 0.0f) voltage = 0.0f;
    if (voltage > ADC_REFERENCE_VOLTAGE) voltage = ADC_REFERENCE_VOLTAGE;
    return (uint16_t)(voltage / ADC_VOLTAGE_SCALE + 0.5f);
}

float utils_dac_to_voltage(uint16_t dac_value) {
    return (float)dac_value * DAC_VOLTAGE_SCALE;
}

uint16_t utils_voltage_to_dac(float voltage) {
    if (voltage < 0.0f) voltage = 0.0f;
    if (voltage > DAC_REFERENCE_VOLTAGE) voltage = DAC_REFERENCE_VOLTAGE;
    return (uint16_t)(voltage / DAC_VOLTAGE_SCALE + 0.5f);
}

uint32_t utils_calculate_pwm_period(uint32_t frequency) {
    // Assuming 170MHz system clock
    uint32_t system_clock = 170000000;
    return system_clock / frequency;
}

uint32_t utils_calculate_pwm_pulse(uint32_t period, uint8_t duty_cycle) {
    return (period * duty_cycle) / 100;
}

// ============================================================================
// Time Utilities
// ============================================================================

uint32_t utils_get_timestamp(void) {
    return HAL_GetTick();
}

void utils_delay_ms(uint32_t ms) {
    HAL_Delay(ms);
}

bool utils_is_timeout(uint32_t start_time, uint32_t timeout_ms) {
    uint32_t current_time = utils_get_timestamp();
    uint32_t elapsed = current_time - start_time;
    return elapsed >= timeout_ms;
}

// ============================================================================
// Buffer Utilities
// ============================================================================

void utils_clear_buffer(uint8_t *buffer, uint32_t size) {
    if (buffer == NULL || size == 0) return;
    memset(buffer, 0, size);
}

void utils_copy_buffer(uint8_t *dest, const uint8_t *src, uint32_t size) {
    if (dest == NULL || src == NULL || size == 0) return;
    memcpy(dest, src, size);
}

bool utils_compare_buffer(const uint8_t *buf1, const uint8_t *buf2, uint32_t size) {
    if (buf1 == NULL || buf2 == NULL) return false;
    return memcmp(buf1, buf2, size) == 0;
} 