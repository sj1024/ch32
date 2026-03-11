# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is a CH32V003 microcontroller example project focused on low-power standby mode functionality using PlatformIO. The project demonstrates how to implement automatic wake-up from standby mode using the Automatic Wake Up (AWU) feature.

### Architecture

- **Platform**: CH32V microcontroller platform with noneos-sdk framework
- **Target MCU**: CH32V003 series (ultra-low-cost RISC-V microcontroller)
- **Build System**: PlatformIO with platform-ch32v
- **Power Management**: Standby mode with AWU (Automatic Wake Up) functionality

### Key Components

- **src/main.c**: Main application demonstrating standby mode entry and AWU wake-up
- **src/ch32v00x_it.c**: Interrupt service routines (NMI, HardFault handlers)
- **include/ch32v00x_it.h**: Interrupt handler declarations
- **platformio.ini**: PlatformIO configuration for CH32V003 targets

## Common Development Commands

### Build and Upload
```shell
# Build the project
pio run

# Upload firmware to target
pio run --target upload

# Upload to specific environment
pio run -e ch32v003f4p6_evt_r0 --target upload
pio run -e genericCH32V003A4M6 --target upload

# Clean build files
pio run --target clean

# Build and upload in one command
pio run --target upload
```

### Monitoring and Debugging
```shell
# Open serial monitor (115200 baud)
pio device monitor

# Monitor with specific baud rate
pio device monitor --baud 115200
```

## Hardware Configuration

### Available Target Boards
- `ch32v003f4p6_evt_r0`: CH32V003F4P6 evaluation board
- `genericCH32V003A4M6`: Generic CH32V003A4M6 configuration

### Serial Communication
- Baud Rate: 115200
- Debug output via USART_Printf

## Code Architecture Details

### Power Management Implementation

The example demonstrates a complete low-power standby mode cycle:

1. **Initialization Phase**:
   - GPIO configuration (all pins set to pull-down for minimal power consumption)
   - External interrupt (EXTI9) setup for wake-up events
   - LSI (Low Speed Internal) clock enable for AWU timing

2. **Standby Mode Entry**:
   - AWU prescaler set to 10240
   - AWU window value set to 25 (determines wake-up timing)
   - System enters standby mode via WFE (Wait For Event)

3. **Wake-up Sequence**:
   - System automatically wakes after AWU timeout
   - USART re-initialization for debug output
   - Normal operation loop with periodic status messages

### Interrupt Architecture

- **NMI_Handler**: Non-Maskable Interrupt handler (empty implementation)
- **HardFault_Handler**: Hard fault exception handler with infinite loop
- **EXTI Configuration**: External interrupt line 9 configured for falling edge wake-up

### Memory Layout Considerations

- Flash programming and execution from CH32V003's limited flash memory
- Stack and heap optimization for ultra-low-cost microcontroller constraints
- Power-optimized GPIO states to minimize leakage current

## Development Guidelines

### Power Optimization Best Practices
- All unused GPIO pins should be configured as pull-down inputs
- Use LSI clock for AWU to maintain low power consumption
- Consider peripheral clock gating when not in use

### Timing Considerations
- AWU timing calculation: Wake-up period = (Prescaler × Window Value) / LSI_frequency
- Current example: (10240 × 25) / ~40kHz ≈ 6.4 seconds wake-up interval

### Serial Debug Output
- Initial delay (2000ms) allows system stabilization before first output
- Debug messages help verify wake-up functionality
- Monitor power consumption patterns through debug output timing

## Hardware Dependencies

- Requires CH32V003 evaluation board or compatible hardware
- Debug probe for firmware upload (WCH-Link or compatible)
- Serial interface for debug output monitoring
- External wake-up sources (optional) can be connected to EXTI9

## Common Issues and Solutions

- **Upload failures**: Check debug probe connection and target board power
- **No serial output**: Verify baud rate (115200) and COM port selection
- **Wake-up timing**: Adjust AWU prescaler and window values for different intervals
- **Power consumption**: Ensure all unused GPIOs are properly configured as pull-down