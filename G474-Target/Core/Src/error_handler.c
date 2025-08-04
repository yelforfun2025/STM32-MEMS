#include "error_handler.h"
#include "parser.h"
#include <string.h>
#include <stdio.h>

// ============================================================================
// Error Handler Implementation
// ============================================================================

static error_info_t last_error = {0};
static error_handler_callback_t custom_handler = NULL;

// ============================================================================
// Private Functions
// ============================================================================

static uint32_t get_timestamp(void) {
    // Simple timestamp using HAL_GetTick()
    return HAL_GetTick();
}

static void default_error_handler(const error_info_t *error) {
    if (error == NULL) return;
    
    // Send error message via UART
    uart_send("ERROR: ");
    uart_send(error_get_string(error->code));
    uart_send(" in ");
    uart_send((char*)error->module);
    uart_send(":");
    uart_send((char*)error->function);
    uart_send(" (line ");
    
    char line_str[16];
    snprintf(line_str, sizeof(line_str), "%lu", error->line);
    uart_send(line_str);
    uart_send(")\r\n");
}

// ============================================================================
// Public Functions
// ============================================================================

void error_init(void) {
    memset(&last_error, 0, sizeof(last_error));
    custom_handler = default_error_handler;
}

void error_set_handler(error_handler_callback_t handler) {
    custom_handler = (handler != NULL) ? handler : default_error_handler;
}

void error_report(app_error_t code, const char *module, const char *function, uint32_t line) {
    // Store error information
    last_error.code = code;
    last_error.timestamp = get_timestamp();
    last_error.module = module;
    last_error.function = function;
    last_error.line = line;
    
    // Call error handler
    if (custom_handler != NULL) {
        custom_handler(&last_error);
    }
}

void error_clear(void) {
    memset(&last_error, 0, sizeof(last_error));
}

app_error_t error_get_last(void) {
    return last_error.code;
}

const char* error_get_string(app_error_t code) {
    switch (code) {
        case APP_OK:
            return "OK";
        case APP_ERROR_INVALID_PARAM:
            return "Invalid Parameter";
        case APP_ERROR_TIMEOUT:
            return "Timeout";
        case APP_ERROR_HARDWARE:
            return "Hardware Error";
        case APP_ERROR_NOT_INITIALIZED:
            return "Not Initialized";
        case APP_ERROR_BUSY:
            return "Busy";
        case APP_ERROR_OUT_OF_RANGE:
            return "Out of Range";
        default:
            return "Unknown Error";
    }
} 