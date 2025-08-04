# G474-Basic: STM32G474 SPI/I2C EEPROM Practice

**Status:** ⚠️ Hardware testing not yet passed. This project is a basic template for practicing SPI/I2C EEPROM access on STM32G474. Use at your own risk.

## Overview
This project is a minimal STM32G474 firmware for practicing communication with I2C and SPI EEPROM chips (M24xx and M95xx series) and basic DAC control. It is intended for learning, experimentation, and hardware bring-up. 

- **MCU:** STM32G474RE
- **Peripherals:** I2C, SPI, UART
- **EEPROM:** Supports M24xx (I2C) and M95xx (SPI) series
- **Interface:** UART command line (USART2)

## Project Status
- Firmware compiles and runs on STM32G474RE
- UART command parser for I2C/SPI EEPROM and DAC
- Hardware testing is **not yet passed** (wiring, chip select, or logic errors may exist)
- Use for code reference or further development

## Features
- Read/write to I2C EEPROM (M24xx)
- Read/write to SPI EEPROM (M95xx)
- Raw SPI transactions
- DAC (AD5664R) control (basic)
- UART command interface for easy testing

## Hardware
- STM32G474RE Nucleo or custom board
- I2C EEPROM (M24xx series) connected to I2C1
- SPI EEPROM (M95xx series) connected to SPI1 (CS: PA4)
- UART2 (TX/RX) for command interface

### Pinout (from `main.h`)
- I2C1: SCL/SDA (check CubeMX for actual pins)
- SPI1: SCK/MISO/MOSI, CS = PA4
- UART2: TX/RX (for PC terminal)

## Usage
Connect to USART2 (default 115200 8N1) and use the following commands:

```
=== STM32G474 Command Help ===
I2C Commands:
  i2c.read  <addr> <reg> <len>           - Read bytes from I2C device
    e.g. i2c.read  0xA2 0x60 10
  i2c.write <addr> <reg> <d1,d2,...>     - Write bytes to I2C device
    e.g. i2c.write 0xA0 0x10 0x12,0x34
SPI Commands:
  spi.<bytes>?<len>                      - Raw SPI write/read
    e.g. spi.0x03,0x00,0x10?4
  spi.m95.write <addr> <d1,d2,...>       - Write to M95 EEPROM (auto WREN)
    e.g. spi.m95.write 0x0100 0xAA,0xBB
  spi.m95.read  <addr> <len>             - Read from M95 EEPROM
    e.g. spi.m95.read  0x0100 4
  spi.m95.status                         - Read M95 status register
  spi.dac.all <v1,v2,v3,v4>              - Write 4 values to AD5664R DAC
    e.g. spi.dac.all 0x0000,0x8000,0xFFFF,0x7FFF
Other:
  help or ?                              - Show this help
===============================
```

- All numbers can be decimal or hex (e.g. 0xA0)
- SPI raw: `spi.<bytes>?<len>` sends bytes, reads <len> bytes back
- I2C/SPI EEPROM: Use correct address and data format for your chip

## Directory Structure
- `Core/Inc/` and `Core/Src/`: Main application, command parser, peripheral init
- `Drivers/BSP/Components/M24xx/`: I2C EEPROM driver
- `Drivers/BSP/Components/M95xx/`: SPI EEPROM driver

## Building
Open with STM32CubeIDE 1.19.0 or later. Build and flash to STM32G474RE.

## License
STMicroelectronics firmware and drivers are under their respective licenses. See LICENSE.txt in driver folders.

---
**Note:** This project is for practice and bring-up. Hardware testing is not yet passed. Contributions and bug reports are welcome. 