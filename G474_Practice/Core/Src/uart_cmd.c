#include "uart_cmd.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include "led_ctrl.h"

#define MAX_CMD_LEN 32

static UART_HandleTypeDef *huart;
static char cmd_buffer[MAX_CMD_LEN];
static uint8_t cmd_index = 0;

// Command handlers
void Cmd_LED(const char *args)
{
    if (strncmp(args, "=ON", 3) == 0)
    {
        LED_SetState(1);
        HAL_UART_Transmit(huart, (uint8_t *)"OK\n", 3, HAL_MAX_DELAY);
    }
    else if (strncmp(args, "=OFF", 4) == 0)
    {
        LED_SetState(0);
        HAL_UART_Transmit(huart, (uint8_t *)"OK\n", 3, HAL_MAX_DELAY);
    }
    else if (strncmp(args, "=BLINK", 6) == 0)
    {
        LED_EnableBlink(1);
        HAL_UART_Transmit(huart, (uint8_t *)"OK\n", 3, HAL_MAX_DELAY);
    }
    else if (strncmp(args, "?", 1) == 0)
    {
        if (LED_IsBlinking())
        {
            HAL_UART_Transmit(huart, (uint8_t *)"BLINK\n", 6, HAL_MAX_DELAY);
        }
        else if (LED_GetState())
        {
            HAL_UART_Transmit(huart, (uint8_t *)"ON\n", 3, HAL_MAX_DELAY);
        }
        else
        {
            HAL_UART_Transmit(huart, (uint8_t *)"OFF\n", 4, HAL_MAX_DELAY);
        }
    }
    else
    {
        HAL_UART_Transmit(huart, (uint8_t *)"NA\n", 3, HAL_MAX_DELAY);
    }
}

void Cmd_TIME(const char *args)
{
    if (args[0] == '=')
    {
        int val = atoi(args + 1);
        if (val > 0 && val < 10000)
        {
            LED_SetBlinkInterval(val);
            HAL_UART_Transmit(huart, (uint8_t *)"OK\n", 3, HAL_MAX_DELAY);
        }
        else
        {
            HAL_UART_Transmit(huart, (uint8_t *)"NA\n", 3, HAL_MAX_DELAY);
        }
    }
    else if (args[0] == '?')
    {
        char response[12];  // Enough for 32-bit number
        uint32_t interval = LED_GetBlinkInterval();
        sprintf(response, "%lu", interval);  // Convert to decimal string
        HAL_UART_Transmit(huart, (uint8_t *)response, strlen(response), HAL_MAX_DELAY);
        HAL_UART_Transmit(huart, (uint8_t *)"\n", 1, HAL_MAX_DELAY);
    }
    else
    {
        HAL_UART_Transmit(huart, (uint8_t *)"NA\n", 3, HAL_MAX_DELAY);
    }
}

void UARTCMD_Init(UART_HandleTypeDef *h)
{
    huart = h;
    cmd_index = 0;
    memset(cmd_buffer, 0, sizeof(cmd_buffer));
}

void UARTCMD_ProcessChar(uint8_t c)
{
    if (c == '\r' || c == '\n')
    {
        if (cmd_index == 0) return;

        cmd_buffer[cmd_index] = '\0';

        // Convert to uppercase
        for (int i = 0; i < cmd_index; i++)
        {
            cmd_buffer[i] = toupper((unsigned char)cmd_buffer[i]);
        }

        // Simple command parsing
        if (strncmp(cmd_buffer, "LED", 3) == 0)
        {
            Cmd_LED(cmd_buffer + 3);  // Pass everything after "LED"
        }
        else if (strncmp(cmd_buffer, "TIME", 4) == 0)
        {
            Cmd_TIME(cmd_buffer + 4);  // Pass everything after "TIME"
        }
        else
        {
            HAL_UART_Transmit(huart, (uint8_t *)"UNKNOWN\n", 8, HAL_MAX_DELAY);
        }

        cmd_index = 0;
    }
    else if (cmd_index < MAX_CMD_LEN - 1)
    {
        cmd_buffer[cmd_index++] = c;
    }
} 