// dac_commands.h
#ifndef DAC_COMMANDS_H
#define DAC_COMMANDS_H

#include "stm32g4xx_hal.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void handle_dac_command(const char *args);

#ifdef __cplusplus
}
#endif

#endif // DAC_COMMANDS_H 