#ifndef PARSER_PWM_H
#define PARSER_PWM_H

#include <stdint.h>

// PWM parser functions
void parser_pwm_process(char* tokens[], int token_count);

// Individual PWM command parsers
void parse_pwm_set_frequency(char* tokens[], int token_count);
void parse_pwm_500(char* tokens[], int token_count);
void parse_pwm_1k(char* tokens[], int token_count);
void parse_pwm_2k(char* tokens[], int token_count);
void parse_pwm_18k(char* tokens[], int token_count);
void parse_pwm_30k(char* tokens[], int token_count);
void pwm_test_channels(void);

#endif // PARSER_PWM_H 