#include "i2c_commands.h"
#include "main.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "parser.h"
#include "utils.h"

extern I2C_HandleTypeDef hi2c1;
#define I2C_TIMEOUT 100

static int i2c_write_bytes(uint8_t addr, uint8_t reg, uint8_t *data, uint8_t length) {
    return HAL_I2C_Mem_Write(&hi2c1, addr, reg, I2C_MEMADD_SIZE_8BIT, data, length, I2C_TIMEOUT) == HAL_OK;
}

static int i2c_read_bytes(uint8_t addr, uint8_t reg, uint8_t *data, uint8_t length) {
    return HAL_I2C_Mem_Read(&hi2c1, addr, reg, I2C_MEMADD_SIZE_8BIT, data, length, I2C_TIMEOUT) == HAL_OK;
}

void handle_i2c_command(const char *args) {
    char copy[128];
    strncpy(copy, args, sizeof(copy));
    copy[sizeof(copy) - 1] = '\0';

    if (strncmp(copy, "write", 5) == 0) {
        uint8_t addr, reg, data[64];
        int count = 0;
        if (sscanf(copy + 5, "%hhx %hhx", &addr, &reg) != 2) {
            uart_send("ERR: format = write <addr> <reg> <data...>\r\n");
            return;
        }

        // Skip to data section
        char *data_str = strchr(copy + 5, ' ');
        if (data_str) data_str = strchr(data_str + 1, ' ');
        if (!data_str) {
            uart_send("ERR: missing data\r\n");
            return;
        }

        count = utils_parse_byte_list(data_str + 1, data, sizeof(data));
        if (count <= 0) {
            uart_send("ERR: no data parsed\r\n");
            return;
        }

        if (i2c_write_bytes(addr, reg, data, count)) {
            uart_send("I2C WRITE OK\r\n");
        } else {
            uart_send("ERR: I2C write failed\r\n");
        }

    } else if (strncmp(copy, "read", 4) == 0) {
        uint8_t addr, reg;
        int len;
        if (sscanf(copy + 4, "%hhx %hhx %d", &addr, &reg, &len) != 3 || len <= 0 || len > 64) {
            uart_send("ERR: format = read <addr> <reg> <len>\r\n");
            return;
        }

        uint8_t buf[64];
        if (i2c_read_bytes(addr, reg, buf, len)) {
            uart_send("I2C READ: ");
            for (int i = 0; i < len; i++) {
                char tmp[8];
                snprintf(tmp, sizeof(tmp), "%02X ", buf[i]);
                uart_send(tmp);
            }
            uart_send("\r\n");
        } else {
            uart_send("ERR: I2C read failed\r\n");
        }

    } else {
        uart_send("ERR: Use format: read <addr> <reg> <len> OR write <addr> <reg> <data...>\r\n");
    }
}
