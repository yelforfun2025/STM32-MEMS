# G474-Spi Project

STM32G474RE microcontroller project with SPI, ADC, GPIO, PWM, and UART communication capabilities.

## Hardware Configuration

### Pin Assignments

| Pin  | Function      | Description                        |
|------|--------------|------------------------------------|
| PA0  | ADC1_IN1     | ADC1 Channel 1 (Analog Input)      |
| PA1  | ADC1_IN2     | ADC1 Channel 2 (Analog Input)      |
| PC3  | ADC1_IN9     | ADC1 Channel 3 (Analog Input)      |
| PB0  | ADC1_IN15    | ADC1 Channel 4 (Analog Input)      |
| PA2  | USART2_TX    | UART Transmit                      |
| PA3  | USART2_RX    | UART Receive                       |
| PA5  | SPI1_SCK     | SPI Clock                          |
| PA6  | SPI1_MISO    | SPI Master In Slave Out            |
| PA7  | SPI1_MOSI    | SPI Master Out Slave In            |
| PB3  | T_SWO        | SWD Debug Output                   |
| PB6  | GPIO_Output  | SPI Chip Select (CS)               |
| PB10 | GPIO_Output  | MEMS_EN (Enable MEMS)              |
| PA8  | TIM1_CH1     | PWM Output (Clock Out)             |
| PA9  | TIM1_CH2     | PWM Output (Clock Out)             |
| PC13 | B1           | Blue Push Button (User Input)      |
| PC14 | RCC_OSC32_IN | 32kHz Crystal Input                |
| PC15 | RCC_OSC32_OUT| 32kHz Crystal Output               |
| PF0  | RCC_OSC_IN   | 24MHz Crystal Input                |
| PF1  | RCC_OSC_OUT  | 24MHz Crystal Output               |

### Peripherals

- **SPI1**: Full-duplex master mode, 664 kbps, 8-bit data
- **USART2**: Asynchronous mode, 115200 baud
- **ADC1**: 12-bit resolution, 4 channels (PA0, PA1, PC3, PB0)
- **GPIO**: PB6 (SPI CS), PB10 (MEMS_EN)
- **PWM**: TIM1, PA8/PA9 (tunable clock out)

## Command Interface

All commands are sent via UART (USART2) at 115200 baud rate.

### Basic Commands

| Command         | Description                |
|----------------|----------------------------|
| `help`         | Show available commands    |
| `echo <message>` | Echo back the message     |

### Debug Commands

| Command            | Description             |
|--------------------|------------------------|
| `debug.start`      | Start debug mode        |
| `debug.stop`       | Reset MCU               |
| `debug.gpio.<PIN>` | Toggle GPIO pin         |
| `debug.list`       | List available pins     |
| `debug.status`     | Show debug status       |

### SPI Commands

| Command                        | Description                        |
|--------------------------------|------------------------------------|
| `spi.read <length>`            | Read SPI data                      |
| `spi.write <data1> <data2> ...`| Write SPI data                     |
| `spi.transfer <tx1> ... <len>` | SPI transfer                       |
| `spi.sync.toggle <0|1>`        | Toggle SPI CS pin for sync         |
| `spi.test`                     | Test SPI communication             |
| `spi.pico.init`                | Initialize picoamp DAC sequence    |

### DAC Commands (AD5664R)

| Command              | Description                |
|----------------------|---------------------------|
| `spi.dac.reset`      | DAC reset                 |
| `spi.dac.internal`   | DAC internal reference    |
| `spi.dac.all`        | DAC all channels          |
| `spi.dac.software`   | DAC software LDAC         |
| `spi.dac.debug`      | DAC debug (state-based)   |
| `spi.dac.debug.stop` | Stop DAC debug execution  |

### ADC Commands

| Command           | Description                                 |
|-------------------|---------------------------------------------|
| `adc.read.adc1`   | Read ADC1 (PA0, PA1, PC3, PB0)              |
| `adc.read.all`    | Read all 4 ADC1 channels                    |

### GPIO Commands

| Command                  | Description                        |
|--------------------------|------------------------------------|
| `gpio.pb6.read`          | Read GPIO PB6                      |
| `gpio.pb6.write <value>` | Write GPIO PB6                     |
| `gpio.mems.en <0|1>`     | Enable/disable MEMS (PB10)         |

### PWM Commands

| Command           | Description                                         |
|-------------------|-----------------------------------------------------|
| `pwm <number>`    | Set PWM frequency (base * 60) on PA8/PA9            |
| `pwm.500`         | Set PWM to 500Hz base (30kHz output)                |
| `pwm.1k`          | Set PWM to 1kHz base (60kHz output)                 |
| `pwm.2k`          | Set PWM to 2kHz base (120kHz output)                |
| `pwm.18k`         | Set PWM to 300Hz base (18kHz output)                |
| `pwm.30k`         | Set PWM to 30kHz base (1.8MHz output)               |
| `pwm.test`        | Test PWM channels individually                      |

## State-Based Execution

Some commands use state-based execution in the main loop:

- **`spi_sync_toggle`**: When enabled, toggles PB6 (SPI CS) every 100ms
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
adc.read.all

# SPI operations
spi.write 0xAA 0x55
spi.read 4
spi.transfer 0x01 0x02 0x03 3
spi.pico.init

# DAC operations
spi.dac.reset
spi.dac.internal
spi.dac.debug

# GPIO control
gpio.pb6.read
gpio.pb6.write 1
gpio.mems.en 1

gpio.mems.en 0

# PWM control
pwm 1000
pwm.18k
pwm.test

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
- Optional: Analog sensors connected to PA0, PA1, PC3, PB0 