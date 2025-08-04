# STM32G474 Target - Reorganized Architecture

## Overview

The STM32G474 Target project has been reorganized to follow a clean, layered architecture that separates concerns and improves maintainability. This document describes the new structure and how to use it.

## Architecture Layers

### 1. Configuration Layer (`app_config.h`)
- **Purpose**: Centralized configuration management
- **Contains**: All application constants, limits, and configuration values
- **Usage**: Modify this file to change application behavior without touching code

```c
// Example: Change ADC resolution
#define ADC_RESOLUTION         12
#define ADC_REFERENCE_VOLTAGE  3.3f
```

### 2. Hardware Abstraction Layer (`hardware_manager.h/c`)
- **Purpose**: Abstract hardware initialization and management
- **Contains**: Hardware handles, status tracking, initialization functions
- **Usage**: Use `hw_init_all()` to initialize all peripherals

```c
// Initialize all hardware
app_error_t result = hw_init_all();
if (result != APP_OK) {
    // Handle error
}
```

### 3. Error Management Layer (`error_handler.h/c`)
- **Purpose**: Centralized error handling and reporting
- **Contains**: Error codes, error reporting functions, error callbacks
- **Usage**: Use `ERROR_REPORT()` macro to report errors

```c
// Report an error
ERROR_REPORT(APP_ERROR_INVALID_PARAM);

// Check for errors
if (error_get_last() != APP_OK) {
    // Handle error
}
```

### 4. Application Layer (`app_manager.h/c`)
- **Purpose**: High-level application logic and state management
- **Contains**: Application state, configuration, control functions
- **Usage**: Use `app_init()` and `app_run()` to start the application

```c
// Initialize and start application
app_error_t result = app_init();
if (result == APP_OK) {
    result = app_run();
}
```

### 5. Utilities Layer (`utils.h/c`)
- **Purpose**: Common utility functions used across the application
- **Contains**: String utilities, parsing functions, conversion functions
- **Usage**: Use utility functions instead of implementing common operations

```c
// Parse a byte value
uint8_t value = utils_parse_byte("0xFF");

// Convert ADC value to voltage
float voltage = utils_adc_to_voltage(adc_value);
```

### 6. Command Interface Layer (`parser.h/c`)
- **Purpose**: UART command parsing and routing
- **Contains**: Command parsing, help system, command routing
- **Usage**: Commands are automatically parsed and routed to appropriate handlers

## New File Structure

```
Core/
├── Inc/
│   ├── app_config.h          # Configuration constants
│   ├── hardware_manager.h    # Hardware abstraction
│   ├── error_handler.h       # Error management
│   ├── app_manager.h         # Application logic
│   ├── utils.h              # Utility functions
│   ├── parser.h             # Command interface
│   ├── adc_commands.h       # ADC commands
│   ├── dac_commands.h       # DAC commands
│   ├── i2c_commands.h       # I2C commands
│   ├── spi_commands.h       # SPI commands
│   ├── pwm_commands.h       # PWM commands
│   ├── gpio_commands.h      # GPIO commands
│   ├── debug_commands.h     # Debug commands
│   └── main.h               # Main header
└── Src/
    ├── hardware_manager.c    # Hardware implementation
    ├── error_handler.c       # Error handling
    ├── app_manager.c         # Application logic
    ├── utils.c              # Utility functions
    ├── parser.c             # Command parsing
    ├── adc_commands.c       # ADC implementation
    ├── dac_commands.c       # DAC implementation
    ├── i2c_commands.c       # I2C implementation
    ├── spi_commands.c       # SPI implementation
    ├── pwm_commands.c       # PWM implementation
    ├── gpio_commands.c      # GPIO implementation
    ├── debug_commands.c     # Debug implementation
    └── main.c               # Main application
```

## Key Improvements

### 1. Separation of Concerns
- **Hardware Layer**: Handles all hardware initialization and management
- **Application Layer**: Manages application state and high-level logic
- **Command Layer**: Handles user interface and command parsing
- **Utility Layer**: Provides common functions used across modules

### 2. Centralized Configuration
- All constants and limits are defined in `app_config.h`
- Easy to modify application behavior without touching code
- Clear documentation of all configuration options

### 3. Error Management
- Centralized error reporting and handling
- Consistent error codes across all modules
- Easy to add custom error handlers

### 4. State Management
- Clear application states (INIT, READY, RUNNING, ERROR, SHUTDOWN)
- Hardware status tracking for each peripheral
- Easy to monitor system health

### 5. Utility Functions
- Common functions centralized in `utils.h/c`
- Consistent string handling, parsing, and conversion
- Reduced code duplication

## New Commands

The reorganized system includes new commands for better system management:

### System Commands
- `status` - Show system status and hardware state
- `health` - Perform system health check
- `reset` - Reset all peripherals

### GPIO Commands
- `gpio.mems.on` - Turn on MEMS_EN (PC0)
- `gpio.mems.off` - Turn off MEMS_EN (PC0)
- `gpio.mems.toggle` - Toggle MEMS_EN (PC0)
- `gpio.mems.status` - Check MEMS_EN status

### Debug Commands
- `debug.start` - Turn all pins to GPIO output for testing
- `debug.stop` - Reset the MCU
- `debug.gpio.<PIN>` - Toggle specific pin for testing
- `debug.list` - List available pins for testing
- `debug.status` - Show debug mode status

### Example Usage
```bash
# Check system status
status

# Perform health check
health

# Reset all peripherals
reset

# Show help
help

# GPIO control
gpio.mems.on
gpio.mems.status
gpio.mems.off

# Debug pin testing
debug.start
debug.gpio.PC0
debug.list
debug.status

## Error Handling

The new error handling system provides:

### Error Codes
- `APP_OK` - Operation successful
- `APP_ERROR_INVALID_PARAM` - Invalid parameter
- `APP_ERROR_TIMEOUT` - Operation timeout
- `APP_ERROR_HARDWARE` - Hardware error
- `APP_ERROR_NOT_INITIALIZED` - Not initialized
- `APP_ERROR_BUSY` - Resource busy
- `APP_ERROR_OUT_OF_RANGE` - Value out of range

### Error Reporting
```c
// Report an error
ERROR_REPORT(APP_ERROR_INVALID_PARAM);

// Check for errors
if (error_get_last() != APP_OK) {
    // Handle error
}
```

## Hardware Configuration

### Pin Assignments (Organized by Function)

#### Communication Interfaces
- **PA2**: USART2_TX (UART Transmit)
- **PA3**: USART2_RX (UART Receive)
- **PA15**: I2C1_SCL (I2C Clock)
- **PB7**: I2C1_SDA (I2C Data)

#### SPI Interface
- **PA4**: SPI1_CS (SPI Chip Select) - MEMS connector Pin7
- **PB3**: SPI1_SCK (SPI Clock) - MEMS connector Pin8
- **PB4**: SPI1_MISO (SPI MISO) - MEMS connector NA
- **PB5**: SPI1_MOSI (SPI MOSI) - MEMS connector Pin6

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
- **PC0**: MEMS_EN (GPIO Output) - MEMS connector Pin5
- **PA5**: LD2 (Green LED)

### Debug Available Pins
The debug system can test the following pins (excluding UART pins):
- **PA0, PA1, PA4, PA5, PA6, PA15** (Port A)
- **PB0, PB1, PB3, PB4, PB5, PB7** (Port B)
- **PC0, PC6, PC7** (Port C)

## Configuration

All configuration is centralized in `app_config.h`:

### ADC Configuration
```c
#define ADC_RESOLUTION         12
#define ADC_REFERENCE_VOLTAGE  3.3f
#define ADC_MAX_VALUE          ((1 << ADC_RESOLUTION) - 1)
```

### DAC Configuration
```c
#define DAC_RESOLUTION         12
#define DAC_REFERENCE_VOLTAGE  3.3f
#define DAC_MAX_VALUE          ((1 << DAC_RESOLUTION) - 1)
```

### PWM Configuration
```c
#define PWM_MIN_FREQUENCY      6000    // 6kHz
#define PWM_MAX_FREQUENCY      3000000 // 3MHz
#define PWM_MIN_DUTY          1       // 1%
#define PWM_MAX_DUTY          99      // 99%
```

## Adding New Features

### 1. Add Configuration
Add new constants to `app_config.h`:
```c
#define NEW_FEATURE_TIMEOUT    1000
#define NEW_FEATURE_MAX_VALUE  1000
```

### 2. Add Error Codes
Add new error codes to `app_config.h`:
```c
typedef enum {
    APP_OK = 0,
    // ... existing codes ...
    APP_ERROR_NEW_FEATURE,
} app_error_t;
```

### 3. Add Utility Functions
Add new utility functions to `utils.h/c`:
```c
// In utils.h
bool utils_validate_new_feature(uint32_t value);

// In utils.c
bool utils_validate_new_feature(uint32_t value) {
    return value <= NEW_FEATURE_MAX_VALUE;
}
```

### 4. Add Application Logic
Add new functions to `app_manager.h/c`:
```c
// In app_manager.h
app_error_t app_new_feature_function(void);

// In app_manager.c
app_error_t app_new_feature_function(void) {
    // Implementation
    return APP_OK;
}
```

### 5. Add Commands
Add new commands to `parser.c`:
```c
if (utils_strcasecmp(cmd, "new.feature") == 0) {
    handle_new_feature_command(cmd + 11);
    return;
}
```

## Benefits of Reorganization

### 1. Maintainability
- Clear separation of concerns
- Easy to locate and modify specific functionality
- Reduced coupling between modules

### 2. Testability
- Each layer can be tested independently
- Clear interfaces between layers
- Easy to mock dependencies

### 3. Extensibility
- Easy to add new features
- Clear patterns for adding new functionality
- Consistent error handling

### 4. Debugging
- Centralized error reporting
- Clear state management
- Easy to trace issues

### 5. Documentation
- Clear architecture documentation
- Consistent code patterns
- Easy to understand structure

## Recent Improvements

### 1. GPIO Control System
- **MEMS_EN Pin**: Added PC0 pin control for MEMS device enable
- **Pin Management**: Centralized GPIO pin definitions and control
- **Status Monitoring**: Real-time status checking for GPIO pins

### 2. Debug System
- **Pin Testing**: Comprehensive debug system for testing all pins
- **Safe Testing**: Excludes UART pins to maintain communication
- **Interactive Control**: Toggle any pin for testing with oscilloscope

### 3. Pin Assignment Organization
- **Functional Grouping**: Pins organized by function rather than pin order
- **Clear Documentation**: Each pin clearly documented with its purpose
- **MEMS Connector Mapping**: SPI and GPIO pins mapped to MEMS connector

### 4. Git Sync Automation
- **Batch Script**: `git-sync.bat` for simple Windows automation
- **PowerShell Script**: `git-sync.ps1` for advanced automation with parameters
- **Error Handling**: Comprehensive error handling and user feedback
- **Automation Ready**: Support for CI/CD workflows

### 5. Enhanced Documentation
- **Updated README**: Comprehensive command reference and examples
- **Pin Assignments**: Reorganized by function for better understanding
- **Debug Pins**: Clear list of available debug pins
- **Usage Examples**: Practical examples for all commands

## Migration Guide

If you have existing code that needs to be updated:

### 1. Update Includes
Replace old includes with new ones:
```c
// Old
#include "parser.h"

// New
#include "app_manager.h"
#include "hardware_manager.h"
#include "error_handler.h"
#include "utils.h"
```

### 2. Update Function Calls
Replace old function calls with new ones:
```c
// Old
parse_byte("0xFF");

// New
utils_parse_byte("0xFF");
```

### 3. Update Error Handling
Replace old error handling with new system:
```c
// Old
if (result != HAL_OK) {
    // Handle error
}

// New
ERROR_CHECK(result == APP_OK, APP_ERROR_HARDWARE);
```

### 4. Update Initialization
Replace old initialization with new system:
```c
// Old
HAL_Init();
SystemClock_Config();
MX_GPIO_Init();
// ... more initialization

// New
app_error_t result = app_init();
if (result != APP_OK) {
    Error_Handler();
}
```

## Development Tools

### Git Sync Scripts
The project includes automated scripts to simplify the git workflow:

#### Batch Script (`git-sync.bat`)
- Simple Windows batch script
- Interactive prompts and progress indication
- Basic error handling

#### PowerShell Script (`git-sync.ps1`)
- Advanced PowerShell script with colored output
- Command-line parameters for automation
- Force and quiet modes for CI/CD

#### Usage Examples
```cmd
# Simple sync
git-sync.bat

# PowerShell with custom message
.\git-sync.ps1 -CommitMessage "Update ADC configuration"

# Automated sync
.\git-sync.ps1 -Force -Quiet
```

### Script Features
- **Repository Validation**: Checks if in git repository
- **Status Display**: Shows current git status
- **Error Handling**: Comprehensive error checking
- **User Confirmation**: Interactive prompts (unless force mode)
- **Progress Indication**: Step-by-step progress display
- **Conflict Handling**: Warns about merge conflicts

## Conclusion

The reorganized architecture provides a clean, maintainable, and extensible foundation for the STM32G474 Target project. The layered approach makes it easy to add new features, debug issues, and maintain the codebase over time. 