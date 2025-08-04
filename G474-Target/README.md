# STM32G474 Target Board

A comprehensive embedded control system based on the STM32G474 microcontroller with UART command interface for ADC, DAC, I2C, and SPI control.

## Features

### Hardware
- **MCU**: STM32G474RET6 (ARM Cortex-M4F, 170MHz)
- **ADC**: 12-bit ADC with continuous monitoring
- **DAC**: 12-bit DAC output (0-3.3V)
- **I2C**: I2C1 interface for sensor/device communication
- **SPI**: SPI1 interface with DAC support
- **UART**: USART2 at 115200 baud for command interface
- **Timers**: TIM3 (PWM), TIM6 (ADC trigger)

### Software
- **UART Command Parser**: Interactive command-line interface
- **ADC Control**: Real-time voltage monitoring and conversion
- **DAC Control**: Analog output generation (0-3.3V)
- **I2C Interface**: Device communication and control
- **SPI Interface**: High-speed data transfer and DAC control
- **Error Handling**: Comprehensive error checking and feedback
- **System Management**: Status monitoring, health checks, and system reset

## Quick Start

### 1. Connect to UART
```bash
# Connect to USART2 at 115200 baud
# Default pins: PA2 (TX), PA3 (RX)
```

### 2. Basic Commands
```bash
help                    # Show all available commands
status                  # Show system status
health                  # Perform health check
adc.read               # Read current ADC value
dac.set 2048          # Set DAC to mid-scale
dac.volt 2.5          # Set DAC to 2.5V
dac.start             # Enable DAC output
```

## Command Reference

### System Commands
| Command | Description | Example |
|---------|-------------|---------|
| `status` | Show system status and hardware state | `status` |
| `health` | Perform system health check | `health` |
| `reset` | Reset all peripherals | `reset` |

### ADC Commands
| Command | Description | Example |
|---------|-------------|---------|
| `adc.read` | Read current ADC value and voltage | `adc.read` |
| `adc.single` | Perform single ADC conversion | `adc.single` |
| `adc.start` | Start continuous ADC monitoring | `adc.start` |
| `adc.stop` | Stop continuous ADC monitoring | `adc.stop` |

### DAC Commands
| Command | Description | Example |
|---------|-------------|---------|
| `dac.set <value>` | Set DAC output (0-4095) | `dac.set 2048` |
| `dac.volt <voltage>` | Set DAC voltage (0.0-3.3V) | `dac.volt 2.5` |
| `dac.start` | Start DAC output | `dac.start` |
| `dac.stop` | Stop DAC output | `dac.stop` |
| `dac.read` | Read current DAC value | `dac.read` |

### PWM Commands
| Command | Description | Example |
|---------|-------------|---------|
| `pwm.freq <freq>` | Set PWM frequency (6k-3M Hz) | `pwm.freq 1000` |
| `pwm.freq.3k` | Set to 3kHz | `pwm.freq.3k` |
| `pwm.freq.30k` | Set to 30kHz | `pwm.freq.30k` |
| `pwm.freq.300k` | Set to 300kHz | `pwm.freq.300k` |
| `pwm.freq.3m` | Set to 3MHz | `pwm.freq.3m` |
| `pwm.start` | Start PWM output | `pwm.start` |
| `pwm.stop` | Stop PWM output | `pwm.stop` |
| `pwm.read` | Read PWM status | `pwm.read` |
| `pwm.duty <percent>` | Set duty cycle (1-99%) | `pwm.duty 50` |

### GPIO Commands
| Command | Description | Example |
|---------|-------------|---------|
| `gpio.mems.on` | Turn on MEMS_EN (PC0) | `gpio.mems.on` |
| `gpio.mems.off` | Turn off MEMS_EN (PC0) | `gpio.mems.off` |
| `gpio.mems.toggle` | Toggle MEMS_EN (PC0) | `gpio.mems.toggle` |
| `gpio.mems.status` | Check MEMS_EN status | `gpio.mems.status` |

### I2C Commands
| Command | Description | Example |
|---------|-------------|---------|
| `i2c.read <addr> <reg> <len>` | Read bytes from I2C device | `i2c.read 0xA2 0x60 10` |
| `i2c.write <addr> <reg> <data>` | Write bytes to I2C device | `i2c.write 0xA0 0x10 0x12,0x34` |

### SPI Commands
| Command | Description | Example |
|---------|-------------|---------|
| `spi.<bytes>?<len>` | Raw SPI write/read | `spi.0x03,0x00,0x10?4` |
| `spi.m95.write <addr> <data>` | Write to M95 EEPROM | `spi.m95.write 0x0100 0xAA,0xBB` |
| `spi.m95.read <addr> <len>` | Read from M95 EEPROM | `spi.m95.read 0x0100 4` |
| `spi.m95.status` | Read M95 status register | `spi.m95.status` |
| `spi.dac.init` | Initialize AD5664R DAC | `spi.dac.init` |
| `spi.dac.all <v1,v2,v3,v4>` | Write to AD5664R DAC | `spi.dac.all 0x0000,0x8000,0xFFFF,0x7FFF` |

### Debug Commands
| Command | Description | Example |
|---------|-------------|---------|
| `debug.start` | Turn all pins to GPIO output | `debug.start` |
| `debug.stop` | Reset the MCU | `debug.stop` |
| `debug.gpio.<PIN>` | Toggle specific pin | `debug.gpio.PC0` |
| `debug.list` | List available pins | `debug.list` |
| `debug.status` | Show debug mode status | `debug.status` |

**Debug Available Pins**: PA0, PA1, PA4, PA5, PA6, PA15, PB0, PB1, PB3, PB4, PB5, PB7, PC0, PC6, PC7

### Utility Commands
| Command | Description | Example |
|---------|-------------|---------|
| `help` or `?` | Show command help | `help` |
| `test.float` | Test float formatting | `test.float` |

## Hardware Configuration

### Pin Assignments

#### Communication Interfaces
- **PA2**: USART2_TX (UART Transmit)
- **PA3**: USART2_RX (UART Receive)
- **PA15**: I2C1_SCL (I2C Clock)
- **PB7**: I2C1_SDA (I2C Data)

#### SPI Interface
- **PA4**: SPI1_SYNC (SPI Chip Select) : Mems connector Pin7
- **PB3**: SPI1_SCK (SPI Clock) : Mems connector Pin8
- **PB4**: SPI1_MISO (SPI MISO) : Mems connector NA
- **PB5**: SPI1_MOSI (SPI MOSI) : MEMS connector Pin6

#### Analog Input/Output
- **PA0**: ADC1_IN1 (Analog Input)
- **PA1**: ADC1_IN2 (Analog Input)
- **PA6**: DAC2_OUT1 (Analog Output)

#### PWM Outputs
- **PC6**: TIM3_CH1 (PWM Output 1)
- **PC7**: TIM3_CH2 (PWM Output 2)
- **PB0**: TIM3_CH3 (PWM Output 3)
- **PB1**: TIM3_CH4 (PWM Output 4)

#### GPIO Control
- **PC0**: MEMS_EN (GPIO Output) : Mems connector Pin5
- **PA5**: LD2 (Green LED)

### Clock Configuration
- **System Clock**: 170MHz
- **APB1**: 170MHz
- **APB2**: 170MHz
- **ADC Clock**: 170MHz
- **I2C Clock**: 170MHz
- **SPI Clock**: 42.5MHz

## ADC Specifications
- **Resolution**: 12-bit (0-4095)
- **Reference Voltage**: 3.3V
- **Input Range**: 0-3.3V
- **Sampling Rate**: Configurable via timer
- **Channels**: ADC1_IN1 (PA0), ADC1_IN2 (PA1)

## DAC Specifications
- **Resolution**: 12-bit (0-4095)
- **Reference Voltage**: 3.3V
- **Output Range**: 0-3.3V
- **Output Impedance**: Low (with buffer enabled)
- **Channel**: DAC2_OUT1 (PA6)

## I2C Configuration
- **Speed**: 100kHz (standard mode)
- **Address Size**: 7-bit
- **Clock Stretching**: Disabled
- **Filter**: Enabled

## SPI Configuration
- **Mode**: Master
- **Data Size**: 8-bit
- **Clock Polarity**: Low
- **Clock Phase**: 1st edge
- **Baud Rate**: 42.5MHz
- **CS**: Software controlled

## Usage Examples

### System Management
```bash
status                  # Check system status
# Output: App State: RUNNING
#         ADC: READY, DAC: READY, I2C: READY, SPI: READY, PWM: READY, UART: READY

health                  # Perform health check
# Output: Health check: OK

reset                   # Reset all peripherals
# Output: Reset completed successfully
```

### Basic ADC Monitoring
```bash
adc.start              # Start continuous monitoring
adc.read               # Read current value
# Output: ADC Value: 2048 (1.65V)
```

### DAC Voltage Control
```bash
dac.volt 2.5          # Set to 2.5V
dac.start             # Enable output
dac.read              # Verify setting
# Output: DAC Value: 3102 (2.49V)
```

### PWM Control
```bash
pwm.freq 1000         # Set frequency to 1kHz
pwm.duty 50           # Set duty cycle to 50%
pwm.start             # Start PWM output
pwm.read              # Check PWM status
```

### GPIO Control
```bash
gpio.mems.on          # Turn on MEMS_EN
gpio.mems.status      # Check status
gpio.mems.off         # Turn off MEMS_EN
gpio.mems.toggle      # Toggle state
```

### I2C Device Communication
```bash
# Read 10 bytes from device 0xA2, register 0x60
i2c.read 0xA2 0x60 10

# Write 2 bytes to device 0xA0, register 0x10
i2c.write 0xA0 0x10 0x12,0x34
```

### SPI DAC Control
```bash
# Initialize AD5664R DAC
spi.dac.init

# Set all 4 channels of AD5664R DAC
spi.dac.all 0x0000,0x8000,0xFFFF,0x7FFF
```

### Debug Pin Testing
```bash
# Start debug mode (all pins become GPIO output)
debug.start

# Toggle specific pins for testing
debug.gpio.PA7    # Toggle PA7 (SPI MOSI)
debug.gpio.PC6    # Toggle PC6 (PWM1)
debug.gpio.PC7    # Toggle PC7 (PWM2)
debug.gpio.PA4    # Toggle PA4 (DAC output)

# List all available pins
debug.list

# Check debug mode status
debug.status

# Reset MCU to exit debug mode
debug.stop
```

## Error Handling

The system provides comprehensive error handling:
- **Invalid commands**: Clear error messages with available options
- **Range checking**: ADC/DAC values validated against limits
- **Communication errors**: I2C/SPI timeout and error detection
- **Format validation**: Input parsing with error feedback
- **System errors**: Centralized error reporting and recovery

## Development

### Project Structure
```
G474-Target/
├── Core/
│   ├── Inc/
│   │   ├── app_config.h          # Configuration constants
│   │   ├── hardware_manager.h    # Hardware abstraction
│   │   ├── error_handler.h       # Error management
│   │   ├── app_manager.h         # Application logic
│   │   ├── utils.h              # Utility functions
│   │   ├── parser.h             # Command interface
│   │   ├── adc_commands.h       # ADC commands
│   │   ├── dac_commands.h       # DAC commands
│   │   ├── i2c_commands.h       # I2C commands
│   │   ├── spi_commands.h       # SPI commands
│   │   ├── pwm_commands.h       # PWM commands
│   │   ├── gpio_commands.h      # GPIO commands
│   │   └── main.h               # Main header
│   └── Src/
│       ├── hardware_manager.c    # Hardware implementation
│       ├── error_handler.c       # Error handling
│       ├── app_manager.c         # Application logic
│       ├── utils.c              # Utility functions
│       ├── parser.c             # Command parsing
│       ├── adc_commands.c       # ADC implementation
│       ├── dac_commands.c       # DAC implementation
│       ├── i2c_commands.c       # I2C implementation
│       ├── spi_commands.c       # SPI implementation
│       ├── pwm_commands.c       # PWM implementation
│       ├── gpio_commands.c      # GPIO implementation
│       └── main.c               # Main application
├── Drivers/
│   └── STM32G4xx_HAL_Driver/
├── G474-Target.ioc
├── ARCHITECTURE.md              # Architecture documentation
└── README.md
```

### Architecture

The project follows a layered architecture for better maintainability:

1. **Configuration Layer** (`app_config.h`) - Centralized configuration
2. **Hardware Layer** (`hardware_manager.h/c`) - Hardware abstraction
3. **Error Layer** (`error_handler.h/c`) - Error management
4. **Application Layer** (`app_manager.h/c`) - Application logic
5. **Utility Layer** (`utils.h/c`) - Common utilities
6. **Command Layer** (`parser.h/c`) - User interface

See `ARCHITECTURE.md` for detailed documentation.

### Building
1. Open project in STM32CubeIDE
2. Build project (Ctrl+B)
3. Flash to target board
4. Connect UART terminal at 115200 baud

### Adding New Commands
1. Add command handler in appropriate `*_commands.c` file
2. Update help string in `parser.c`
3. Add command routing in `handle_command()` function
4. Use utility functions from `utils.h` for common operations
5. Follow error handling patterns from `error_handler.h`

## Troubleshooting

### Common Issues
- **UART not responding**: Check baud rate (115200) and connections
- **ADC showing 0**: Verify input voltage and connections
- **DAC not outputting**: Ensure `dac.start` was called
- **I2C errors**: Check device address and connections
- **SPI errors**: Verify CS pin and device connections
- **PWM not working**: Check PWM pin connections (PC6, PC7)
- **System errors**: Use `status` and `health` commands to diagnose
- **Pin testing**: Use `debug.start` to test pin connections with oscilloscope

### Debug Commands
```bash
test.float              # Test float formatting
adc.read               # Check ADC functionality
dac.read               # Check DAC functionality
debug.start             # Start pin testing mode
debug.gpio.PA7         # Toggle PA7 for testing
debug.list              # List all available pins
```

### System Management Commands
```bash
status                  # Check system status
health                  # Perform health check
reset                   # Reset all peripherals
```

## License

This project is provided as-is for educational and development purposes.

## Version History

- **v1.0**: Initial release with ADC, DAC, I2C, and SPI support
- **v1.1**: Added comprehensive error handling and float formatting fixes
- **v1.2**: Simplified DAC commands and improved command parsing
- **v2.0**: Complete architecture reorganization with layered design
  - Added centralized configuration management
  - Implemented hardware abstraction layer
  - Added comprehensive error handling system
  - Created application state management
  - Added system monitoring commands (status, health, reset)
  - Centralized utility functions 