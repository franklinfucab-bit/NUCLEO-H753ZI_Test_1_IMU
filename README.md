# NUCLEO-H753ZI — Flight Controller (Agile Sensor Test)

STM32H753ZI firmware for the **Flight Controller** node in a three-board UAV system.  
This repo covers IMU integration (BMI270) and the foundations for attitude control.

---

## Hardware

| Board | Role |
|---|---|
| **NUCLEO-H753ZI** (this repo) | Flight Controller — 480 MHz, PID attitude control |
| NUCLEO-G431KB | ESC — FOC motor control via CORDIC |
| NUCLEO-L433RC-P | Ground Station — telemetry & command relay |

**MCU:** STM32H753ZI — Cortex-M7 @ 480 MHz, 2 MB Flash, 1 MB RAM  
**Sensor:** BMI270 6-axis IMU (SPI)

---

## Project Structure

```
├── Core/
│   ├── Inc/          # Application headers (main.h, HAL config, IRQ handlers)
│   ├── Src/          # Application source (main.c, HAL MSP, IRQ, syscalls)
│   └── Lib/          # Third-party libs (bmi270_sensor_api)
├── Drivers/
│   ├── CMSIS/        # ARM CMSIS headers
│   ├── STM32H7xx_HAL_Driver/  # ST HAL for H7
│   └── BSP/          # Board support (NUCLEO-H7xx)
├── EWARM/            # IAR Workbench project files
├── STM32H753XX_FLASH.ld       # Linker script
├── startup_stm32h753xx.s      # Startup assembly
├── STM32Make.make             # Build system (GNU Make)
├── STM32-for-VSCode.config.yaml
└── NUCLEO-H753ZI_Test_0.ioc   # STM32CubeMX project file
```

---

## Toolchain

- **Compiler:** `arm-none-eabi-gcc` 15.2.1 (xpack)
- **Build:** GNU Make via `STM32Make.make`
- **IDE:** VS Code + [STM32 for VSCode](https://marketplace.visualstudio.com/items?itemName=bmd.stm32-for-vscode) extension
- **Flash/Debug:** OpenOCD 0.12.0 + ST-Link (on-board)
- **Flags:** `-mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard -Og`

### Build

```bash
make -f STM32Make.make
```

Or use the **STM32 for VSCode** extension build task (`Ctrl+Shift+B`).

### Flash

```bash
make -f STM32Make.make flash
```

---

## Key Peripherals (NUCLEO-H753ZI)

| Peripheral | Pin(s) | Use |
|---|---|---|
| USART3 (VCP) | PD8/PD9 | Debug UART via ST-Link USB |
| SPI1 | PA5/PA6/PA7 | BMI270 IMU |
| I2C1 | PB8/PB9 | Auxiliary sensors |
| FDCAN1 | PD0/PD1 | FC ↔ ESC (G431KB) |
| FDCAN2 | PB5/PB6 | FC ↔ Ground Station (L433RC-P) |
| LD1 (green) | PB0 | Status |
| LD3 (red) | PB14 | Fault |

---

## FDCAN Message Plan

| Direction | Content |
|---|---|
| FC → ESC | Throttle setpoint, arm/disarm, mode |
| ESC → FC | Motor RPM, temperature, fault flags |
| FC ↔ GS | Attitude/altitude telemetry, waypoints, mode commands |

---

## Roadmap

- [x] BMI270 SPI driver integration
- [ ] FreeRTOS task structure
- [ ] Attitude estimation (complementary / Madgwick filter)
- [ ] PID attitude control loop
- [ ] FDCAN link to G431KB ESC
- [ ] FDCAN/UART telemetry to L433RC-P ground station
- [ ] RC input parsing

---

## License

Private project — all rights reserved.
