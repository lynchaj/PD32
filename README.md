# PD32

![PD32 assembled board](PD32-FRONT.jpg)

**PD32** is a public-domain NS32K single-board computer card for an 8-bit PC/ISA host. The repository contains the KiCad schematics and PCB, fabrication files, PAL logic equations, bootstrap ROM source, and DOS-hosted software used by the project.

## Micro Cornucopia Article Review

The October 1986 *Micro Cornucopia* NS32K article is a useful historical implementation guide for this project: it describes the architecture and working methods behind an NS32016-based coprocessor card for an IBM PC. It is included under `reference/Micro_Cornucopia_32_Oct86.pdf` because many details remain directly relevant to PD32’s memory organization, PC/NS32K communication, reset behavior, address decoding, and bootstrap process.

## What It Is

The board is built around the National Semiconductor NS32K family:

- NS32016 32-bit CPU
- NS32201 timing control unit
- NS32202 interrupt control unit
- NS32081 floating-point unit
- NS32082 memory management unit
- DP8419 DRAM controller
- 27256 EPROMs for the bootstrap ROM
- DIP sockets for PAL/GAL-type address and bus logic

The NS32016 has a 32-bit data/logic orientation while PD32 uses an 8-bit PC/ISA interface. A block of 32-bit memory is therefore connected to the NS32K side, while parallel I/O registers and interrupts transfer data and service requests between the coprocessor and the host PC.

## Design

### Architecture

The KiCad project separates the design into major sheets:

- `CPU.kicad_sch` — CPU, co-processors, clocks, reset, and control logic
- `DRAM-CON.kicad_sch` — DRAM control and refresh support
- `DRAM-EPROM.kicad_sch` — EPROM, DRAM, and memory decode connections
- `INT-ADD.kicad_sch` — interrupt control and address decoding
- `PD32.kicad_sch` — top-level sheet interconnections
- `PD32.kicad_pcb` — PCB layout and 8-bit ISA edge connector

The host-facing side uses the PC/ISA bus connector and a small set of address, interrupt, and parallel I/O connections. The NS32K side uses EPROM and DRAM, the NS32202 interrupt controller, the NS32201 timing unit, and the DP8419 DRAM controller. The programmable logic parts implement bus/data direction, memory decoding, DRAM timing, and ISA/CPU address-range control.

### Memory and I/O

The bootstrap source in `ROM/rom.a32` configures a 16-bit NS32016 build with low memory starting at `0x00800000` and high memory ending near `0x00FBFFFF`. The ROM initializes the interrupt control unit and refresh timing, wakes and tests DRAM, sizes installed memory, clears memory, and enters a host communication loop.

PD32 exposes host and NS32K communication through parallel I/O registers. The ROM protocol supports host operations identified by `R` (read), `W` (write), and `E` (execute). The execute operation starts an image from NS32K memory after the host has loaded it.

The `PARIO` and `INT86` values in the ROM source are part of the board’s memory/interrupt interface and must agree with the selected jumper and address settings. Changing the host software port or base address requires matching the board configuration.

### Programmable Logic

The PAL equations are stored in `GALs/*.pal` and implement portions of the bus and memory control system:

- `646a.pal`, `646b.pal`, `lhu646.pal` — 74LS646-style bus/data control
- `dram.pal` — DRAM control
- `dec32.pal`, `lhudec32.pal` — address decoding

Program these devices from the supplied equations using a compatible GAL/PAL programmer. Before power-up, confirm the programmed part number, polarity, and socket designation against `PD32-schematic.pdf` and `PD32.csv`.

## Construction

### Files and Materials

Start with:

- `PD32.kicad_pro` — KiCad project
- `PD32.kicad_sch` and `PD32.kicad_pcb` — editable source
- `PD32-schematic.pdf` and `PD32-PCB.pdf` — reference drawings
- `Gerbers/` — PCB fabrication files
- `PD32.csv` and `PD32-bom.zip` — bill of materials
- `bom/ibom.html` — interactive placement and BOM reference
- `photos/` — photographs of the assembled board

The BOM includes an 8-bit ISA edge connector, 27256 UV-EPROM sockets/devices, PAL sockets, NS32016/NS32201/NS32202/NS32081/NS32082 support parts, a DP8419 DRAM controller, SIMM-type DRAM positions, 74-series logic, resistors, capacitors, crystal, LED, jumpers, and mounting hardware.

### Assembly Sequence

1. Fabricate or obtain the PCB from the supplied Gerbers or KiCad layout.
2. Inspect the board for solder shorts, open traces, edge damage, and lifted pads.
3. Fit and solder low-profile passive components first, followed by IC sockets and headers.
4. Use the interactive BOM to verify reference designators and component values.
5. Orient keyed sockets and polarized components correctly. Pay particular attention to electrolytic capacitor polarity and integrated-circuit pin 1 marks.
6. Program the PAL/GAL devices with the matching `.pal` equations.
7. Insert the NS32K, support, logic, and ROM devices into sockets only after cleaning the board and confirming voltage and pin orientation.
8. Install the EPROM image and any required jumper configuration.
9. Inspect the assembly under good light and compare the bottom and top sides against `PD32-PCB.pdf` and `bom/ibom.html`.

### Jumper and Address Configuration

The board has jumper fields for EPROM selection, write-select behavior, interrupt selection, I/O address, memory test, and EPROM write/VPP control:

- `J1 /ISEL` — interrupt or select configuration
- `J2 / INT SEL` — interrupt selection
- `J3 / IO ADDR` — host I/O address selection
- `J4 / MEM TST` — memory test jumper
- `J5 / EPROM` — EPROM selection
- `J6 / EPROM WS` — EPROM write-select
- `J7 / ADD WS` — address write-select
- `JP1 / VPP` — programming voltage jumper

Do not place `JP1` in a programming-voltage position during normal operation unless explicitly using a compatible programming procedure. Remove or disconnect programming voltage jumpers before installing the board in a computer.

The board has an LED on the NS32K output side. The bootstrap source turns it on during initialization and clears it after successful memory testing.

## Operation

### Host Requirements

PD32 is intended for an 8-bit PC/ISA host. A suitable host must have an available ISA slot and a compatible base I/O address/interrupt configuration. Because this is vintage hardware, verify total-card spacing, bus electrical compatibility, and power requirements before inserting the board.

### Boot and Startup

On power-up or reset, the NS32016 bootstrap performs the following operations:

1. Checks the CPU/register path using alternating 32-bit test patterns.
2. Initializes the NS32201/interrupt control timing registers and starts refresh.
3. Waits for DRAM to become ready.
4. Wakes and identifies the available DRAM range.
5. Runs a cold-start destructive memory test or a quick non-destructive test.
6. Clears NS32K memory after the test.
7. Establishes a host protocol loop for read, write, and execute requests.

A failure in CPU or memory startup aborts the bootstrap. For NS32016/NS32032 variants, an error byte is sent to the PC-side interface; some configurations retain the status LED to indicate a permanent error.

### Software

The `Software/pd32/` directory contains DOS-host tools and source for the host/NS32K system:

- `unix.exe`, `unix.c`, and related assembly/object files — DOS-side UNIX/PD32 support
- `rboot.exe` and `rboot.c` — remote or host boot utilities
- `dump32.c` — memory dump utility
- `chport.exe` and `chport.c` — utility for changing the configured PC I/O base port
- `n32k.asm`, `cpuid.asm`, `serdrv.asm` — NS32K and serial/CPU support code
- `makefile` — historical DOS-era build rules

`chport.c` changes the base port in `unix.exe`. Its valid range is hexadecimal `100h` through `400h`, and it writes the base plus two, four, and six as the four configured port values. Use it carefully and retain a backup of `unix.exe`:

```text
chport 300
```

This historical software was built for old DOS and 16-bit executables. Modern systems may require DOS emulation, a period PC, or a compatible development environment to run or rebuild it.

The makefile uses an older linker-style build (`ln`) and assumes PCDOS-targeted C and assembly defines. It is primarily a historical build record; the supplied executables and object files preserve a known project state.

## Safety and Vintage-Hardware Notes

- Power off and unplug the host before installing or removing PD32.
- Never insert or remove ICs with power applied.
- Use ESD precautions and preserve socket and IC part numbers.
- Do not apply EPROM VPP or programming voltage to devices that are not rated for programming mode.
- Verify the ISA bus supply and all voltage rails with a meter before fitting installed CPU and memory devices.
- The NS32K bootstrap is historical code that performs destructive memory testing during cold starts. Back up any host software and verify that this behavior is acceptable before booting unknown memory configurations.

## Repository Map

- `CPU.kicad_sch` — CPU circuitry
- `DRAM-CON.kicad_sch` — DRAM timing/control
- `DRAM-EPROM.kicad_sch` — memory devices
- `INT-ADD.kicad_sch` — interrupts/address decode
- `GALs/` — programmable logic equations
- `ROM/rom.a32` — bootstrap source
- `Software/pd32/` — DOS and NS32K-era tools
- `reference/` — datasheets and historical article
- `photos/` and assembled-board JPGs — construction and inspection photos
- `Gerbers/` — fabrication data
- `PD32-schematic.pdf` and `PD32-PCB.pdf` — printable design references
