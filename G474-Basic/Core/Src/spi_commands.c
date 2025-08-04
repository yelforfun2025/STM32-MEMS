#include "spi_commands.h"
#include "main.h"
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include "parser.h"
#include "stm32g474xx.h"

extern SPI_HandleTypeDef hspi1;

#define SPI_CS_GPIO GPIOA
#define SPI_CS_PIN GPIO_PIN_4

static void spi_cs_low(void) {
    HAL_GPIO_WritePin(SPI_CS_GPIO, SPI_CS_PIN, GPIO_PIN_RESET);
}
static void spi_cs_high(void) {
    HAL_GPIO_WritePin(SPI_CS_GPIO, SPI_CS_PIN, GPIO_PIN_SET);
}
static void spi_tx(uint8_t *data, uint16_t len) {
    spi_cs_low();
    HAL_SPI_Transmit(&hspi1, data, len, HAL_MAX_DELAY);
    spi_cs_high();
}
static void spi_txrx(uint8_t *tx, uint8_t *rx, uint16_t len) {
    spi_cs_low();
    HAL_SPI_TransmitReceive(&hspi1, tx, rx, len, HAL_MAX_DELAY);
    spi_cs_high();
}

// --- DAC Commands ---
void handle_spi_dac_command(const char *args) {
    if (strncmp(args, "all", 3) != 0) {
        uart_send("ERR: only 'spi.dac.all' supported\r\n");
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
    int txlen = parse_byte_list(byte_list, txbuf, sizeof(txbuf));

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
