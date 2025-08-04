#ifndef ERROR_HANDLER_H
#define ERROR_HANDLER_H

#include "app_config.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// Error Handler
// ============================================================================

// Error information structure
typedef struct {
    app_error_t code;
    uint32_t timestamp;
    const char *module;
    const char *function;
    uint32_t line;
} error_info_t;

// Error handler function type
typedef void (*error_handler_callback_t)(const error_info_t *error);

// Function prototypes
void error_init(void);
void error_set_handler(error_handler_callback_t handler);
void error_report(app_error_t code, const char *module, const char *function, uint32_t line);
void error_clear(void);
app_error_t error_get_last(void);
const char* error_get_string(app_error_t code);

// Error reporting macro
#define ERROR_REPORT(code) error_report(code, __FILE__, __FUNCTION__, __LINE__)

// Error checking macro
#define ERROR_CHECK(condition, error_code) \
    do { \
        if (!(condition)) { \
            ERROR_REPORT(error_code); \
            return error_code; \
        } \
    } while(0)

#ifdef __cplusplus
}
#endif

#endif // ERROR_HANDLER_H 