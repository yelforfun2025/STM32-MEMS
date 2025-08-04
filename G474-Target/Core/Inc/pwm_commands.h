// pwm_commands.h
#ifndef PWM_COMMANDS_H
#define PWM_COMMANDS_H

#include "stm32g4xx_hal.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// PWM frequency and duty cycle limits are defined in app_config.h

void handle_pwm_command(const char *args);

#ifdef __cplusplus
}
#endif

#endif // PWM_COMMANDS_H 