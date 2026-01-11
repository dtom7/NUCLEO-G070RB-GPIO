# NUCLEO-G070RB - GPIO

This repository contains bare-metal C firmware for toggling the user LED using the user button on the **NUCLEO-G070RB** development board with **STM32G070RB** (ARM Cortex-M0+) microcontroller. 

## Project Architecture
This project is configured for a Linux/Unix environment using the GNU Arm Embedded Toolchain and OpenOCD.

The build system uses a **Makefile** to handle incremental compilation, dependency tracking (via `.d` files), and flashing via ST-Link.

## Prerequisites
Ensure you have the following tools installed and added to your system `PATH`:
* **Compiler**: `arm-none-eabi-gcc`
* **Debugger/Programmer**: `openocd` (specifically version 0.12.0 or newer)
* **Build Tool**: `make`

## Makefile Targets
You can run the following commands in the terminal:

| Target | Description |
| :--- | :--- |
| **make all** | The default target. Alias for `make build`. |
| **make build** | Compiles all source files in `Src/`, generates object files in `Build/`, and links them into `main.elf`. |
| **make flash** | Uses OpenOCD to upload the compiled `main.elf` to the STM32 target. It performs a reset and verify automatically. |
| **make clean** | Deletes the `Build/` directory, removing all binaries, object files, and dependency trackers. |

---

## Directory Structure
* **Src/**: All `.c` source files.
* **Inc/**: Project headers and CMSIS/Hardware Abstraction headers.
* **Linker/**: Contains `stm32_ls.ld`, the linker script defining the memory map (Flash/RAM) for the G070RB.
* **Build/**: (Auto-generated) Contains `.o` (object), `.d` (dependency), and the final `.elf` binary.



## Technical Configuration
* **Core**: ARM Cortex-M0+ (`-mcpu=cortex-m0plus`)
* **Optimization**: `-O0` (Disabled for easier debugging)
* **Debug Info**: `-g` (Included for GDB support)
* **Standard**: `gnu11`
* **Flags**: `-ffreestanding -nostdlib` (Indicates a bare-metal environment without a standard OS library)

---

## Notes for Developers
* **Incremental Builds**: The Makefile uses the `-MMD` flag. If you change a header file (`.h`), the Makefile will automatically detect which `.c` files need to be recompiled.
* **OpenOCD Path**: The current `flash` target uses a specific path for OpenOCD scripts. If your environment differs, update the `OPENOCD` variable in the Makefile.