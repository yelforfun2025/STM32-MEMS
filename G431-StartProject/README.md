# G431-StartProject

STM32G431KB microcontroller project with comprehensive peripheral support including SPI, I2C, ADC, DAC, PWM, GPIO, and UART communication capabilities.

## Hardware Configuration

### MCU Information
- **MCU**: STM32G431KBT6
- **Package**: LQFP32
- **Clock**: 170 MHz
- **Flash**: 128 KB
- **RAM**: 32 KB

### Pin Assignments

| Pin | Function | Description | Label |
|-----|----------|-------------|-------|
| PA0 | ADC1_IN1 | ADC1 Channel 1 (Analog Input) | |
| PA1 | OPAMP1_VINP | Operational Amplifier Input | |
| PA2 | USART2_TX | UART Transmit | |
| PA3 | USART2_RX | UART Receive | |
| PA4 | DAC1_OUT1 | DAC Output 1 (Analog Output) | |
| PA5 | SPI1_SCK | SPI Clock | |
| PA6 | SPI1_MISO | SPI Master In Slave Out | |
| PA7 | SPI1_MOSI | SPI Master Out Slave In | |
| PA8 | TIM1_CH1 | PWM Output 1 | |
| PA9 | TIM1_CH2 | PWM Output 2 | |
| PA13* | SYS_JTMS-SWDIO | SWD Debug Interface | T_SWDIO |
| PA14* | SYS_JTCK-SWCLK | SWD Debug Interface | T_SWCLK |
| PA15 | I2C1_SCL | I2C Clock | |
| PB0 | GPIO_Output | SPI Chip Select | SP1_SYNC |
| PB3* | SYS_JTDO-SWO | SWD Debug Output | T_SWO |
| PB4 | GPIO_Output | MEMS Enable | MEMS_EN |
| PB7 | I2C1_SDA | I2C Data | |

*Debug pins are reserved for programming and debugging

### Peripherals

- **SPI1**: Full-duplex master mode, 8-bit data
- **I2C1**: Standard I2C mode, 100 kHz
- **USART2**: Asynchronous mode, 115200 baud
- **ADC1**: 12-bit resolution, 2 channels (PA0, OPAMP1)
- **DAC1**: 12-bit resolution, 1 channel (PA4)
- **OPAMP1**: Programmable Gain Amplifier
- **TIM1**: PWM generation, 2 channels (PA8, PA9)
- **TIM6**: Basic timer for timing functions
- **GPIO**: 2 output pins (PB0, PB4)

## Command Interface

All commands are sent via UART (USART2) at 115200 baud rate.

### Basic Commands

| Command | Description | Example |
|---------|-------------|---------|
| `help` | Show available commands | `help` |
| `echo <message>` | Echo back the message | `echo Hello World` |

### SPI Commands

| Command | Description | Example |
|---------|-------------|---------|
| `spi.read <length>` | Read SPI data | `spi.read 4` |
| `spi.write <data1> <data2> ...` | Write SPI data | `spi.write 0xAA 0x55` |
| `spi.transfer <tx1> <tx2> ... <length>` | SPI transfer | `spi.transfer 0xAA 0x55 2` |
| `spi.sync.toggle <0\|1>` | Toggle SPI CS pin | `spi.sync.toggle 1` |
| `spi.test` | Test SPI communication | `spi.test` |
| `spi.test.stop` | Stop SPI test execution | `spi.test.stop` |

### DAC Commands

| Command | Description | Example |
|---------|-------------|---------|
| `spi.dac.reset` | DAC reset | `spi.dac.reset` |
| `spi.dac.init` | Initialize DAC sequence | `spi.dac.init` |
| `spi.dac.internal` | Enable internal reference | `spi.dac.internal` |
| `spi.dac.all <v1,v2,v3,v4>` | Write to all DAC channels | `spi.dac.all 0x0000,0x8000,0xFFFF,0x7FFF` |
| `spi.dac.software` | Enable software LDAC | `spi.dac.software` |
| `spi.dac.debug` | Start DAC debug mode | `spi.dac.debug` |
| `spi.dac.debug.stop` | Stop DAC debug execution | `spi.dac.debug.stop` |

### GPIO Commands

| Command | Description | Example |
|---------|-------------|---------|
| `gpio.pb0.read` | Read GPIO PB0 (SP1_SYNC) | `gpio.pb0.read` |
| `gpio.pb0.write <value>` | Write GPIO PB0 (SP1_SYNC) | `gpio.pb0.write 1` |
| `gpio.pb4.read` | Read GPIO PB4 (MEMS_EN) | `gpio.pb4.read` |
| `gpio.pb4.write <value>` | Write GPIO PB4 (MEMS_EN) | `gpio.pb4.write 0` |

### PWM Commands

| Command | Description | Example |
|---------|-------------|---------|
| `pwm <number>` | Set PWM frequency (base * 60) | `pwm 300` |
| `pwm.500` | Set PWM to 500Hz base (30kHz output) | `pwm.500` |
| `pwm.1k` | Set PWM to 1kHz base (60kHz output) | `pwm.1k` |
| `pwm.2k` | Set PWM to 2kHz base (120kHz output) | `pwm.2k` |
| `pwm.18k` | Set PWM to 300Hz base (18kHz output) | `pwm.18k` |
| `pwm.30k` | Set PWM to 30kHz base (1.8MHz output) | `pwm.30k` |
| `pwm.test` | Test PWM channels | `pwm.test` |

### ADC Commands

| Command | Description | Example |
|---------|-------------|---------|
| `adc.read.adc1` | Read ADC1 (PA0, PA1) | `adc.read.adc1` |
| `adc.read.all` | Read all 2 ADC1 channels | `adc.read.all` |

### Debug Commands

| Command | Description | Example |
|---------|-------------|---------|
| `debug.start` | Start debug mode | `debug.start` |
| `debug.stop` | Reset MCU | `debug.stop` |
| `debug.gpio.<PIN>` | Toggle GPIO pin | `debug.gpio.PA0` |
| `debug.list` | List available pins | `debug.list` |
| `debug.status` | Show debug status | `debug.status` |

**Debug Available Pins**: PA0, PA1, PA2, PA3, PA4, PA5, PA6, PA7, PA8, PA9, PA15, PB0, PB4, PB7

## Hardware Connections

### Communication Interfaces
- **PA2**: USART2_TX (UART Transmit)
- **PA3**: USART2_RX (UART Receive)
- **PA15**: I2C1_SCL (I2C Clock)
- **PB7**: I2C1_SDA (I2C Data)

### SPI Interface
- **PA5**: SPI1_SCK (SPI Clock)
- **PA6**: SPI1_MISO (SPI MISO)
- **PA7**: SPI1_MOSI (SPI MOSI)
- **PB0**: SP1_SYNC (SPI Chip Select)

### Analog Input/Output
- **PA0**: ADC1_IN1 (Analog Input)
- **PA1**: OPAMP1_VINP (Operational Amplifier Input)
- **PA4**: DAC1_OUT1 (Analog Output)

### PWM Outputs
- **PA8**: TIM1_CH1 (PWM Output 1)
- **PA9**: TIM1_CH2 (PWM Output 2)

### GPIO Control
- **PB0**: SP1_SYNC (GPIO Output - SPI CS)
- **PB4**: MEMS_EN (GPIO Output - MEMS Enable)

## Project Structure

```
G431-StartProject/
├── Core/
│   ├── Inc/           # Header files
│   ├── Src/           # Source files
│   └── Startup/       # Startup files
├── Drivers/           # STM32 HAL drivers
├── Debug/             # Build output
├── G431-StartProject.ioc  # STM32CubeMX configuration
└── README.md          # This file
```

## Building and Programming

### Prerequisites
- STM32CubeIDE or compatible IDE
- STM32CubeMX 6.15.0 or later
- STM32G431KB Nucleo board or compatible hardware

### Build Steps
1. Open project in STM32CubeIDE
2. Build the project (Ctrl+B)
3. Connect ST-Link programmer
4. Program the device

### UART Connection
- **Baud Rate**: 115200
- **Data Bits**: 8
- **Stop Bits**: 1
- **Parity**: None
- **Flow Control**: None

## Features

- **Multi-protocol Communication**: SPI, I2C, UART
- **Analog Processing**: ADC, DAC, Operational Amplifier
- **Digital Control**: PWM, GPIO
- **Command Interface**: Comprehensive UART command parser
- **Debug Support**: Built-in debug commands and GPIO control
- **Real-time Control**: Interrupt-driven communication

## Notes

- The project uses interrupt-driven UART communication
- SPI is configured for master mode with software chip select
- PWM outputs are on TIM1 channels 1 and 2
- ADC includes both direct input (PA0) and operational amplifier input (PA1)
- DAC output is available on PA4
- Debug pins (PA13, PA14, PB3) are reserved for programming

## Troubleshooting

1. **UART not working**: Check baud rate (115200) and connections
2. **SPI communication issues**: Verify chip select (PB0) and clock polarity
3. **PWM not outputting**: Check TIM1 configuration and GPIO settings
4. **ADC readings incorrect**: Verify reference voltage and input range
5. **DAC output issues**: Check DAC initialization and output enable

For additional support, refer to the STM32G431 reference manual and datasheet. 