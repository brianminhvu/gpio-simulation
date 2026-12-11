# GPIO/FPGA I/O Simulation

This repository contains a small bare-metal ARM Cortex-M3 firmware that demonstrates
two simulated GPIO/FPGA I/O LEDs. The firmware writes an LED state word to a
memory-mapped LED register and reports each state change through ARM semihosting.

The LED sequence is:

1. Both LEDs off
2. LED 1 on
3. LED 2 on
4. Both LEDs on
5. Both LEDs off

After the sequence, the firmware enters `WFI` and remains in a low-power loop.

## Hardware model

- Target CPU: ARM Cortex-M3
- Instruction set: Thumb
- Flash: 4 MiB at `0x00000000`
- RAM: 4 MiB at `0x20000000`
- Initial stack pointer: top of RAM
- LED register: `0x40028000`

The LED register uses the two least-significant bits:

| Value | LED state |
| --- | --- |
| `0` | Both LEDs off |
| `1` | LED 1 on |
| `2` | LED 2 on |
| `3` | Both LEDs on |

The firmware masks writes with `0x03`, so higher bits do not affect the LED state.

## Primitives

- `src/main.c` contains the application logic, LED register access, delay loop,
  and semihosting output.
- `startup/startup.c` provides the initial vector table and reset handler.
- `linker.ld` defines the ARM Cortex-M memory layout and section placement.
- `Makefile` builds the ELF firmware and linker map.

## Requirements

To build the firmware, install the GNU Arm Embedded toolchain:

- GCC: `arm-none-eabi-gcc`
- Binutils: `arm-none-eabi-ld` or the toolchain-provided linker
- GNU Make

No standard C library or runtime is required. The firmware is built with
freestanding compiler and linker options.

Optional requirements for running the firmware:

- QEMU with its ARM system emulator (`qemu-system-arm`)
- A machine model that supports ARM semihosting

## Build

Build the firmware from the repository root:

```sh
make
```

This creates:

- `build/firmware.elf` - executable firmware image
- `build/firmware.map` - linker map

Clean generated build files with:

```sh
make clean
```

## Run with QEMU

The firmware can be tested with a Cortex-M QEMU machine that supports semihosting.
For example:

```sh
qemu-system-arm \
  -M lm3s6965evb \
  -nographic \
  -semihosting \
  -kernel build/firmware.elf
```

The console should show messages such as:

```text
Starting GPIO/FPGAIO project...
LEDs OFF
LED 1 ON
LED 2 ON
BOTH LEDs ON
BOTH LEDs OFF
```

Exit QEMU with `Ctrl+A`, then `X`.

`lm3s6965evb` is an example machine model. The LED register is simulation-specific;
the firmware must be adapted or mapped to the target FPGA/QEMU peripheral model
if it is expected to drive real LEDs.