#ifndef PARSER_SPI_H
#define PARSER_SPI_H

#include "main.h"
#include "uart_parser.h"

// SPI parser function declarations
void parser_spi_read(uint32_t length);
void parser_spi_write(uint8_t* data, uint8_t data_count);
void parser_spi_transfer(uint8_t* tx_data, uint8_t* rx_data, uint8_t length);

// SPI helper functions
void spi_transmit_data(uint8_t* data, uint32_t length);
void spi_receive_data(uint8_t* buffer, uint32_t length);
void spi_transfer_data(uint8_t* tx_data, uint8_t* rx_data, uint32_t length);

// DAC AD5664R specific functions
void parser_spi_dac_reset(void);
void parser_spi_dac_internal_ref(void);
void parser_spi_dac_all_channels(void);
void parser_spi_dac_software_ldac(void);
void parser_spi_dac_debug(void);
void parser_spi_dac_debug_stop(void);
void parser_spi_sync_toggle(uint8_t enable);
void parser_spi_test(void);
void parser_spi_test_stop(void);

// ADC functions
void parser_adc_read_adc1(void);
void parser_adc_read_adc2(void);
void parser_adc_read_all(void);

#endif // PARSER_SPI_H 