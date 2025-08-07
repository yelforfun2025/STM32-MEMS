#include "parser_spi.h"
#include "uart_parser.h"
#include "stm32g4xx_hal.h"
#include <stdint.h>

extern SPI_HandleTypeDef hspi1;

// Software CS control (PB6)
static void spi_cs_low(void) {
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);  // CS active (low)
}

static void spi_cs_high(void) {
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);    // CS inactive (high)
}

// Transmit data via SPI with software CS
void spi_transmit_data(uint8_t* data, uint32_t length) {
    spi_cs_low();
    HAL_SPI_Transmit(&hspi1, data, length, 1000);
    spi_cs_high();
}

// Receive data via SPI with software CS
void spi_receive_data(uint8_t* buffer, uint32_t length) {
    spi_cs_low();
    HAL_SPI_Receive(&hspi1, buffer, length, 1000);
    spi_cs_high();
}

// Transfer data via SPI with software CS (simultaneous transmit/receive)
void spi_transfer_data(uint8_t* tx_data, uint8_t* rx_data, uint32_t length) {
    spi_cs_low();
    HAL_SPI_TransmitReceive(&hspi1, tx_data, rx_data, length, 1000);
    spi_cs_high();
}

// Parse and execute SPI read command: spi.read <length>
void parser_spi_read(uint32_t length) {
    uint8_t rx_buffer[32];
    char response[128];
    int offset = 0;
    
    if (length > 32) {
        uart_parser_send_error("Length too large (max 32)");
        return;
    }
    
    // Read data
    spi_receive_data(rx_buffer, length);
    
    // Format response
    for (uint32_t i = 0; i < length; i++) {
        offset += snprintf(response + offset, sizeof(response) - offset, 
                          "%02X ", rx_buffer[i]);
    }
    
    uart_parser_send_ok(response);
}

// Parse and execute SPI write command: spi.write <data1> <data2> ...
void parser_spi_write(uint8_t* data, uint8_t data_count) {
    if (data_count > 32) {
        uart_parser_send_error("Data count too large (max 32)");
        return;
    }
    
    // Write data
    spi_transmit_data(data, data_count);
    
    uart_parser_send_ok("Write completed");
}

// Parse and execute SPI transfer command: spi.transfer <tx1> <tx2> ... <length>
void parser_spi_transfer(uint8_t* tx_data, uint8_t* rx_data, uint8_t length) {
    if (length > 32) {
        uart_parser_send_error("Length too large (max 32)");
        return;
    }
    
    // Transfer data (simultaneous transmit/receive)
    spi_transfer_data(tx_data, rx_data, length);
    
    // Format response with received data
    char response[128];
    int offset = 0;
    for (uint32_t i = 0; i < length; i++) {
        offset += snprintf(response + offset, sizeof(response) - offset, 
                          "%02X ", rx_data[i]);
    }
    
    uart_parser_send_ok(response);
} 

// DAC AD5664R specific functions
void parser_spi_dac_reset(void) {
    // FULL RESET command: 0x280001 (2621441 decimal)
    uint8_t reset_cmd[3] = {0x28, 0x00, 0x01};
    spi_transmit_data(reset_cmd, 3);
    uart_parser_send_ok("DAC reset completed");
}

void parser_spi_dac_internal_ref(void) {
    // ENABLE INTERNAL REFERENCE command: 0x380001 (3670017 decimal)
    uint8_t internal_ref_cmd[3] = {0x38, 0x00, 0x01};
    spi_transmit_data(internal_ref_cmd, 3);
    uart_parser_send_ok("Internal reference enabled");
}

void parser_spi_dac_all_channels(void) {
    // ENABLE ALL DAC CHANNELS command: 0x20000F (2097167 decimal)
    uint8_t all_channels_cmd[3] = {0x20, 0x00, 0x0F};
    spi_transmit_data(all_channels_cmd, 3);
    uart_parser_send_ok("All DAC channels enabled");
}

void parser_spi_dac_software_ldac(void) {
    // ENABLE SOFTWARE LDAC command: 0x300000 (3145728 decimal)
    uint8_t software_ldac_cmd[3] = {0x30, 0x00, 0x00};
    spi_transmit_data(software_ldac_cmd, 3);
    uart_parser_send_ok("Software LDAC enabled");
}

void parser_spi_picoamp_init(void){
    //2621441 Decimal or 0x280001 to command FULL RESET
    //3670017 Decimal or 0x380001 to command ENABLE INTERNAL REFERENCE
    //2097167 Decimal or 0x20000F to command ENABLE ALL DAC CHANNELS
    //3145728 Decimal or 0x300000 to command ENABLE SOFTWARE LDAC
    parser_spi_dac_reset();
    parser_spi_dac_internal_ref();
    parser_spi_dac_all_channels();
    parser_spi_dac_software_ldac();
    uart_parser_send_ok("MEMS Picoamp initialization completed");
}

// DAC debug function - sets state for main loop execution
void parser_spi_dac_debug(void) {
    // Set the state variable to trigger execution in main loop
    extern volatile uint8_t spi_reset_internal;
    spi_reset_internal = 1;
    
    uart_parser_send_ok("DAC debug state set - execution will occur in main loop");
}

// DAC debug stop function - clears the state to stop execution
void parser_spi_dac_debug_stop(void) {
    // Clear the state variable to stop execution in main loop
    extern volatile uint8_t spi_reset_internal;
    spi_reset_internal = 0;
    
    uart_parser_send_ok("DAC debug state cleared - execution stopped");
}

// SPI sync toggle control function
void parser_spi_sync_toggle(uint8_t enable) {
    extern volatile uint8_t spi_sync_toggle;
    spi_sync_toggle = enable;
    
    if (enable) {
        uart_parser_send_ok("SPI sync toggle enabled - CS pin will toggle every 100ms");
    } else {
        uart_parser_send_ok("SPI sync toggle disabled");
    }
}

// Simple SPI test function - sets state for main loop execution
void parser_spi_test(void) {
    // Set the state variable to trigger execution in main loop
    extern volatile uint8_t spi_test;
    spi_test = 1;   
    uart_parser_send_ok("SPI test state set - execution will occur in main loop");
} 

void parser_spi_test_stop(void) {
    // Clear the state variable to stop execution in main loop
    extern volatile uint8_t spi_test;
    spi_test = 0;
    uart_parser_send_ok("SPI test state cleared - execution stopped");
}

// ADC read function - reads ADC1 all 4 channels (PA0, PA1, PC3, PB0)
void parser_adc_read_adc1(void) {
    extern ADC_HandleTypeDef hadc1;
    uint32_t adc_values[4];
    
    // Start ADC conversion
    HAL_ADC_Start(&hadc1);
    
    // Read all 4 channels
    for (int i = 0; i < 4; i++) {
        if (HAL_ADC_PollForConversion(&hadc1, 1000) == HAL_OK) {
            adc_values[i] = HAL_ADC_GetValue(&hadc1);
        } else {
            adc_values[i] = 0xFFFF; // Error value
        }
    }
    
    HAL_ADC_Stop(&hadc1);
    
    char response[128];
    snprintf(response, sizeof(response), "ADC1 - PA0: %lu, PA1: %lu, PC3: %lu, PB0: %lu", 
             adc_values[0], adc_values[1], adc_values[2], adc_values[3]);
    uart_parser_send_ok(response);
}

// ADC read function - reads ADC2 both channels (PC0, PC1)
void parser_adc_read_adc2(void) {
    extern ADC_HandleTypeDef hadc2;
    uint32_t adc_values[2];
    
    // Start ADC conversion
    HAL_ADC_Start(&hadc2);
    
    // Read both channels
    for (int i = 0; i < 2; i++) {
        if (HAL_ADC_PollForConversion(&hadc2, 1000) == HAL_OK) {
            adc_values[i] = HAL_ADC_GetValue(&hadc2);
        } else {
            adc_values[i] = 0xFFFF; // Error value
        }
    }
    
    HAL_ADC_Stop(&hadc2);
    
    char response[64];
    snprintf(response, sizeof(response), "ADC2 - PC0: %lu, PC1: %lu", 
             adc_values[0], adc_values[1]);
    uart_parser_send_ok(response);
}

// ADC read all function - reads all 4 ADC1 channels (PA0, PA1, PC3, PB0)
void parser_adc_read_all(void) {
    extern ADC_HandleTypeDef hadc1;
    uint32_t adc1_values[4];
    
    // Read ADC1 (4 channels)
    HAL_ADC_Start(&hadc1);
    for (int i = 0; i < 4; i++) {
        if (HAL_ADC_PollForConversion(&hadc1, 1000) == HAL_OK) {
            adc1_values[i] = HAL_ADC_GetValue(&hadc1);
        } else {
            adc1_values[i] = 0xFFFF; // Error value
        }
    }
    HAL_ADC_Stop(&hadc1);
    
    char response[128];
    snprintf(response, sizeof(response),
             "ADC1 - PA0: %lu, PA1: %lu, PC3: %lu, PB0: %lu",
             adc1_values[0], adc1_values[1], adc1_values[2], adc1_values[3]);
    uart_parser_send_ok(response);
} 