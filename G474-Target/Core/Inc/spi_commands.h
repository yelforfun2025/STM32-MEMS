// spi_commands.h
#ifndef SPI_COMMANDS_H
#define SPI_COMMANDS_H

#ifdef __cplusplus
extern "C" {
#endif

void handle_spi_command(const char *args);
void spi_debug_tick(void);

#ifdef __cplusplus
}
#endif

#endif // SPI_COMMANDS_H
