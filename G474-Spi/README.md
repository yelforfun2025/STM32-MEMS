# G474-Spi Project

STM32G474RE microcontroller project with SPI, ADC, GPIO, and UART communication capabilities.

## Hardware Configuration

### Pin Assignments

| Pin | Function | Description |
|-----|----------|-------------|
| PA0 | ADC1_IN1 | ADC1 Channel 1 (Analog Input) |
| PA1 | ADC1_IN2 | ADC1 Channel 2 (Analog Input) |
| PA2 | USART2_TX | UART Transmit |
| PA3 | USART2_RX | UART Receive |
| PA5 | SPI1_SCK | SPI Clock |
| PA6 | SPI1_MISO | SPI Master In Slave Out |
| PA7 | SPI1_MOSI | SPI Master Out Slave In |
| PB3 | T_SWO | SWD Debug Output |
| PB6 | GPIO_Output | SPI Chip Select (CS) |
| PC0 | ADC2_IN6 | ADC2 Channel 6 (Analog Input) |
| PC1 | ADC2_IN7 | ADC2 Channel 7 (Analog Input) |
| PC13 | B1 | Blue Push Button (User Input) |
| PC14 | RCC_OSC32_IN | 32kHz Crystal Input |
| PC15 | RCC_OSC32_OUT | 32kHz Crystal Output |
| PF0 | RCC_OSC_IN | 24MHz Crystal Input |
| PF1 | RCC_OSC_OUT | 24MHz Crystal Output |

### Peripherals

- **SPI1**: Full-duplex master mode, 664 kbps, 8-bit data
- **USART2**: Asynchronous mode, 115200 baud
- **ADC1**: 12-bit resolution, Channel 1 (PA0)
- **ADC2**: 12-bit resolution, Channel 6 (PC0)
- **GPIO**: PB6 configured as output (SPI CS)

## Command Interface

All commands are sent via UART (USART2) at 115200 baud rate.

### Basic Commands

| Command | Description |
|---------|-------------|
| `help` | Show available commands |
| `echo <message>` | Echo back the message |

### Debug Commands

| Command | Description |
|---------|-------------|
| `debug.start` | Start debug mode |
| `debug.stop` | Reset MCU |
| `debug.gpio.<PIN>` | Toggle GPIO pin |
| `debug.list` | List available pins |
| `debug.status` | Show debug status |

### SPI Commands

| Command | Description |
|---------|-------------|
| `spi.read <length>` | Read SPI data |
| `spi.write <data1> <data2> ...` | Write SPI data |
| `spi.transfer <tx1> <tx2> ... <length>` | SPI transfer |
| `spi.sync.toggle <0\|1>` | Toggle SPI CS pin for sync |
| `spi.test` | Test SPI communication |

### DAC Commands (AD5664R)

| Command | Description |
|---------|-------------|
| `spi.dac.reset` | DAC reset |
| `spi.dac.internal` | DAC internal reference |
| `spi.dac.all` | DAC all channels |
| `spi.dac.software` | DAC software LDAC |
| `spi.dac.debug` | DAC debug (state-based) |
| `spi.dac.debug.stop` | Stop DAC debug execution |

### ADC Commands

| Command | Description |
|---------|-------------|
| `adc.read.adc1` | Read ADC1 (PA0) |
| `adc.read.adc2` | Read ADC2 (PC0) |
| `adc.read.all` | Read all ADC channels |

### GPIO Commands

| Command | Description |
|---------|-------------|
| `gpio.pb6.read` | Read GPIO PB6 |
| `gpio.pb6.write <value>` | Write GPIO PB6 |

## State-Based Execution

Some commands use state-based execution in the main loop:

- **`spi_sync_toggle`**: When enabled, toggles PB6 (SPI CS) every 100ms
- **`spi_reset_internal`**: When enabled, executes DAC reset/internal reference sequence continuously
- **`spi_test`**: When enabled, sends test pattern 10 times then auto-clears

## Build and Flash

1. Open project in STM32CubeIDE
2. Build the project
3. Flash to STM32G474RE board
4. Connect to UART2 (PA2/PA3) at 115200 baud

## Communication Protocol

- Commands are sent via UART with CR/LF termination
- Responses include status: `OK:` for success, `ERROR:` for failure
- ADC values are returned as decimal numbers (0-4095 for 12-bit)
- SPI data is transmitted in hexadecimal format

## Example Usage

```
# Read ADC values
adc.read.adc1
adc.read.adc2
adc.read.all

# SPI operations
spi.write 0xAA 0x55
spi.read 4
spi.transfer 0x01 0x02 0x03 3

# DAC operations
spi.dac.reset
spi.dac.internal
spi.dac.debug

# GPIO control
gpio.pb6.read
gpio.pb6.write 1

# Debug operations
debug.start
debug.gpio.PA0
debug.status
```

## Project Structure

```
G474-Spi/
├── Core/
│   ├── Inc/           # Header files
│   └── Src/           # Source files
├── Drivers/           # STM32 HAL drivers
├── G474-Spi.ioc      # STM32CubeMX configuration
└── README.md         # This file
```

## Hardware Requirements

- STM32G474RE Nucleo board
- USB cable for programming and UART communication
- Optional: SPI DAC (AD5664R) connected to SPI1
- Optional: Analog sensors connected to PA0 and PC0 