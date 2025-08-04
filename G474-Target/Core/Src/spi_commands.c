#include "spi_commands.h"
#include "main.h"
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include "parser.h"
#include "stm32g474xx.h"
#include "utils.h"

extern SPI_HandleTypeDef hspi1;

// Global debug flag
static volatile uint8_t spi_debug_active = 0;

// CS control functions for AD5664R
static void spi_cs_low(void) {
    HAL_GPIO_WritePin(SPI1_SYNC_GPIO_Port, SPI1_SYNC_Pin, GPIO_PIN_RESET);
}

static void spi_cs_high(void) {
    HAL_GPIO_WritePin(SPI1_SYNC_GPIO_Port, SPI1_SYNC_Pin, GPIO_PIN_SET);
    // 15ns delay - approximately 3 cycles at 170MHz
    __NOP(); __NOP(); __NOP();
}

static void spi_tx(uint8_t *data, uint16_t len) {
    spi_cs_low();
    HAL_SPI_Transmit(&hspi1, data, len, HAL_MAX_DELAY);
    spi_cs_high();
}

// Debug function that can be called from main loop
void spi_debug_tick(void) {
    if (spi_debug_active) {
        static uint8_t cmd0[] = {0x28, 0x00, 0x01}; // 0x280001 FULL RESET
        static uint8_t cmd1[] = {0x38, 0x00, 0x01}; // 0x380001 ENABLE INTERNAL REFERENCE
        static int toggle = 0;
        if (toggle == 0) {
            spi_tx(cmd0, 3);
        } else {
            spi_tx(cmd1, 3);
        }
        toggle = !toggle;
        // Small delay between transmissions
        for (volatile int i = 0; i < 1000; i++) {
            __NOP();
        }
    }
}
// static void spi_txrx(uint8_t *tx, uint8_t *rx, uint16_t len) {
//     spi_cs_low();
//     HAL_SPI_TransmitReceive(&hspi1, tx, rx, len, HAL_MAX_DELAY);
//     spi_cs_high();
// }

// --- DAC Commands ---
void handle_spi_dac_command(const char *args) {
    if (strncmp(args, "init", 4) == 0) {
        // Command: spi.dac.init - Initialize AD5664R DAC
        uart_send("Initializing AD5664R DAC...\r\n");
        
        // 1. FULL RESET: 0x280001 (2621441 decimal)
        uint8_t reset_cmd[] = {0x28, 0x00, 0x01};
        spi_tx(reset_cmd, 3);
        uart_send("1. Full reset sent\r\n");
        
        // 2. ENABLE INTERNAL REFERENCE: 0x380001 (3670017 decimal)
        uint8_t ref_cmd[] = {0x38, 0x00, 0x01};
        spi_tx(ref_cmd, 3);
        uart_send("2. Internal reference enabled\r\n");
        
        // 3. ENABLE ALL DAC CHANNELS: 0x20000F (2097167 decimal)
        uint8_t enable_cmd[] = {0x20, 0x00, 0x0F};
        spi_tx(enable_cmd, 3);
        uart_send("3. All DAC channels enabled\r\n");
        
        // 4. ENABLE SOFTWARE LDAC: 0x300000 (3145728 decimal)
        uint8_t ldac_cmd[] = {0x30, 0x00, 0x00};
        spi_tx(ldac_cmd, 3);
        uart_send("4. Software LDAC enabled\r\n");
        
        uart_send("AD5664R DAC initialization complete!\r\n");
        return;
    }
    
    if (strncmp(args, "all", 3) != 0) {
        uart_send("ERR: only 'spi.dac.init' and 'spi.dac.all' supported\r\n");
        return;
    }

    char *value_str = strchr(args, ' ');
    if (!value_str) {
        uart_send("ERR: missing DAC values\r\n");
        return;
    }

    uint16_t values[4];
    int count = 0;
    char *token = strtok(value_str + 1, ",");
    while (token && count < 4) {
        values[count++] = (uint16_t)strtol(token, NULL, 0);
        token = strtok(NULL, ",");
    }

    if (count != 4) {
        uart_send("ERR: need 4 DAC values\r\n");
        return;
    }

    uint8_t cmds[4][3] = {
        {0x30, values[0] >> 8, values[0] & 0xFF},  // DAC A
        {0x34, values[1] >> 8, values[1] & 0xFF},  // DAC B
        {0x38, values[2] >> 8, values[2] & 0xFF},  // DAC C
        {0x3C, values[3] >> 8, values[3] & 0xFF},  // DAC D
    };

    for (int i = 0; i < 4; i++) {
        spi_tx(cmds[i], 3);
    }

    uart_send("DAC ALL OK\r\n");
}

// --- Raw SPI Command Handler ---
void handle_spi_command(const char *args) {
    if (strncmp(args, "dac.", 4) == 0) {
        handle_spi_dac_command(args + 4);
        return;
    }

    // Manual CS control commands
    if (strncmp(args, "cs.low", 6) == 0) {
        spi_cs_low();
        uart_send("SPI CS: LOW\r\n");
        return;
    }
    
    if (strncmp(args, "cs.high", 7) == 0) {
        spi_cs_high();
        uart_send("SPI CS: HIGH\r\n");
        return;
    }
    
    if (strncmp(args, "cs.toggle", 9) == 0) {
        HAL_GPIO_TogglePin(SPI1_SYNC_GPIO_Port, SPI1_SYNC_Pin);
        GPIO_PinState state = HAL_GPIO_ReadPin(SPI1_SYNC_GPIO_Port, SPI1_SYNC_Pin);
        uart_send("SPI CS: ");
        uart_send(state == GPIO_PIN_SET ? "HIGH\r\n" : "LOW\r\n");
        return;
    }
    
    if (strncmp(args, "cs.status", 9) == 0) {
        GPIO_PinState state = HAL_GPIO_ReadPin(SPI1_SYNC_GPIO_Port, SPI1_SYNC_Pin);
        uart_send("SPI CS Status: ");
        uart_send(state == GPIO_PIN_SET ? "HIGH\r\n" : "LOW\r\n");
        return;
    }
    
    if (strncmp(args, "debug", 5) == 0) {
        if (strncmp(args + 6, "start", 5) == 0) {
            spi_debug_active = 1;
            uart_send("SPI Debug Mode: STARTED - Sending 0x280001 continuously\r\n");
            uart_send("Use 'spi.debug.stop' to stop\r\n");
        } else if (strncmp(args + 6, "stop", 4) == 0) {
            spi_debug_active = 0;
            uart_send("SPI Debug Mode: STOPPED\r\n");
        } else {
            uart_send("ERR: Unknown debug command\r\n");
            uart_send("Usage: spi.debug.start, spi.debug.stop\r\n");
        }
        return;
    }

    // legacy SPI.raw format
    char copy[128];
    strncpy(copy, args, sizeof(copy));
    copy[sizeof(copy)-1] = 0;

    char *quest = strchr(copy, '?');
    char *byte_list = strtok(copy, "?");
    if (!byte_list) {
        uart_send("ERR: bad SPI syntax\r\n");
        return;
    }

    uint8_t txbuf[64], rxbuf[64];
    int txlen = utils_parse_byte_list(byte_list, txbuf, sizeof(txbuf));

    if (quest) {
        int rxlen = atoi(quest + 1);
        if (rxlen <= 0 || rxlen > sizeof(rxbuf)) {
            uart_send("ERR: bad read length\r\n");
            return;
        }

        spi_cs_low();
        HAL_SPI_Transmit(&hspi1, txbuf, txlen, HAL_MAX_DELAY);
        HAL_SPI_Receive(&hspi1, rxbuf, rxlen, HAL_MAX_DELAY);
        spi_cs_high();

        uart_send("SPI READ: ");
        for (int i = 0; i < rxlen; i++) {
            char tmp[8];
            snprintf(tmp, sizeof(tmp), "%02X ", rxbuf[i]);
            uart_send(tmp);
        }
        uart_send("\r\n");

    } else {
        spi_tx(txbuf, txlen);
        uart_send("SPI WRITE OK\r\n");
    }
}
