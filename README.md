# PD32

![PD32 assembled board](PD32-FRONT.jpg)

**PD32** is a public-domain NS32K single-board computer card for an 8-bit PC/ISA host. The repository contains the KiCad schematics and PCB, fabrication files, PAL logic equations, bootstrap ROM source, host software, and construction photographs.

## What It Is

The board is built around the National Semiconductor NS32K family:

- **NS32016** CPU
- **NS32081** floating-point unit
- **NS32082** memory-management unit
- **NS32201** timing-control unit
- **NS32202** interrupt-controller support
- **27256** EPROM sockets
- 30-pin **SIMM** DRAM sockets
- **DP8419** DRAM support circuitry
- An 8-bit **PC/ISA** edge connector

The board acts as an NS32K I/O processor. The host PC loads executable sections into NS32K memory, sends read/write/execute requests over a parallel interface, and receives status and data in return.

```text
PC host software
      |
      | ISA I/O ports / parallel packets
      v
PD32 interface logic
      |
      v
NS32016 CPU
      |  +-- NS32081 FPU
      |  +-- NS32082 MMU
      |  +-- NS32201 timing
      |
      +-- EPROM bootstrap
      +-- SIMM DRAM
```

## Design

### CPU and control

`CPU.kicad_sch` implements the NS32K processor system. Its control signals include clock phases, reset, ready, address-strobe, data-direction, processor status, interrupt, and hold/bus-arbitration signals. The CPU sheet uses a 20 MHz crystal and the NS32201 timing unit to generate system timing.

The ROM source in `ROM/rom.a32` is configured for the NS32016 board:

```text
nb8   = 0
nb16  = 1
nb32  = 0
nb332 = 0
```

This source can be adapted for other NS32K board variants through those configuration switches.

### Memory and bootstrap

`DRAM-EPROM.kicad_sch` contains the EPROM and SIMM memory implementation.

- Two 27256 EPROM devices provide bootstrap storage.
- Eight 30-pin SIMM sockets provide dynamic-RAM expansion.
- `GALs/dram.pal` describes DRAM refresh and timing state logic.
- `DRAM-CON.kicad_sch` contains the DP8419 and supporting TTL logic.
- `ROM/rom.a32` initializes the board, tests RAM, swaps RAM into low memory, and enters a host-command loop.

At reset, the bootstrap:

1. Checks basic CPU register behavior.
2. Initializes the NS32K ICU and DRAM refresh hardware.
3. Detects and tests memory.
4. Clears usable RAM.
5. Sends a ready status byte to the host.
6. Waits for six-byte read, write, or execute packets.

### Address decoding and host interface

`DRAM-CON.kicad_sch`, `INT-ADD.kicad_sch`, and `PD32.kicad_sch` implement the address and bus interface.

- `GALs/dec32.pal` decodes RAM, EPROM, parallel I/O, interrupt address, and low-memory swap regions.
- `GALs/646a.pal`, `GALs/646b.pal`, `GALs/lhu646.pal`, and `GALs/lhudec32.pal` implement bus/transceiver and decoder variants.
- `INT-ADD.kicad_sch` contains interrupt/address and 74LS646 bus-interface logic.
- `PD32.kicad_sch` includes the 62-pin 8-bit ISA-PC edge connector.

The EPROM is initially mapped to low memory. After reset and RAM testing, the ROM swaps RAM into the low-memory region.

![PD32 rear view](PD32-BACK.jpg)

## Repository Layout

```text
CPU.kicad_sch          CPU, FPU, MMU, TCU, and control devices
DRAM-EPROM.kicad_sch   EPROM and SIMM memory
DRAM-CON.kicad_sch     DRAM controller and glue logic
INT-ADD.kicad_sch      Interrupt and address interface
PD32.kicad_sch         Top-level schematic and ISA connector
PD32.kicad_pcb         KiCad PCB layout
PD32.kicad_pro         KiCad project
PD32-schematic.pdf     Printable schematic
PD32-PCB.pdf           Printable PCB drawing
PD32.csv               Exported bill of materials
PD32-bom.zip           Distribution bill of materials
Gerbers/               PCB fabrication output
GALs/                  PAL logic equations
ROM/rom.a32            NS32K bootstrap source
Software/pd32/         Legacy DOS host software
bom/ibom.html          Interactive board assembly diagram
photos/                Construction photographs
reference/             NS32K and component reference documents
```

## Construction

### Fabricate the PCB

Open `PD32.kicad_pro` in KiCad. Review the schematic sheets and PCB, then use the complete Gerber set in `Gerbers/` for fabrication:

- Copper and paste layers
- Front and rear solder mask
- Front and rear silkscreen
- Component and drill files
- Board edge cuts
- KiCad Gerber job file

Use `PD32-PCB.pdf` for a human-readable board drawing and `PD32.csv` or `PD32-bom.zip` for parts procurement. The exported BOM contains 87 component entries.

### Assemble the board

1. Inspect the bare board for obvious fabrication defects.
2. Install resistors and low-profile ceramic capacitors first.
3. Install jumper headers, connectors, sockets, and low-voltage logic components.
4. Install polarized capacitors, observing polarity.
5. Install the 20 MHz crystal and any indicated timing components.
6. Install 30-pin SIMM sockets and 27256 EPROM sockets.
7. Install the NS32016 CPU and optional companion devices.
8. Install the DP8419, PAL/GAL devices, TTL support components, and 8-bit ISA edge connector.
9. Inspect every IC for correct orientation and pin 1 alignment.
10. Check power and ground continuity before applying power.

![Assembly view](photos/PD32.jpg)

### Program programmable devices

Program or verify the required devices using the source in `GALs/`:

| Source | Function |
|---|---|
| `GALs/dec32.pal` | 32016 memory-address decoder |
| `GALs/dram.pal` | DRAM timing and refresh logic |
| `GALs/646a.pal` | 74LS646 bus-interface logic |
| `GALs/646b.pal` | Bus-interface variant |
| `GALs/lhu646.pal` | Low/high-byte bus-interface logic |
| `GALs/lhudec32.pal` | Low/high-byte decoder variant |

Match each equation to the exact PAL/GAL type required by the bill of materials and the target programmer.

The 27256 EPROMs must contain a binary assembled from `ROM/rom.a32`. The ROM source is written for a legacy NS32016 assembler and includes support switches for 32008, 32016, 32032, and 32332 configurations.

### Bill of materials and assembly views

- [Interactive assembly BOM](bom/ibom.html)
- [Exported BOM](PD32.csv)
- [KiCad PCB layout](PD32.kicad_pcb)
- [Schematic PDF](PD32-schematic.pdf)
- [PCB PDF](PD32-PCB.pdf)

Additional construction photographs:

- [IMG_1223.JPG](photos/IMG_1223.JPG)
- [IMG_1224.JPG](photos/IMG_1224.JPG)
- [IMG_1225.JPG](photos/IMG_1225.JPG)
- [IMG_1226.JPG](photos/IMG_1226.JPG)
- [IMG_1227.JPG](photos/IMG_1227.JPG)
- [IMG_1228.JPG](photos/IMG_1228.JPG)
- [IMG_1229.JPG](photos/IMG_1229.JPG)

## Operation

### Host environment

The host software under `Software/pd32/` is legacy DOS software for an x86 PC. `n32k.asm` defines the default ISA I/O ports:

| Function | Default port |
|---|---:|
| Data | `0x170` |
| Reset | `0x172` |
| NS32K interrupt | `0x174` |
| x86 interrupt | `0x176` |

The port values are assembled as words in `n32k.asm` and may need to be changed for a different host or I/O configuration.

The host side supports 8088, 8086, NEC V20/V30, 80186/80188, and 80286 identification in `cpuid.asm`. The low-level assembly adapts data transfer instructions for the detected host CPU.

### First power-up

1. Confirm all PAL/GAL devices and EPROMs are programmed and installed correctly.
2. Confirm SIMM polarity, orientation, and socket seating.
3. Disconnect the board from the host if any address or reset jumper is being changed.
4. Insert the board into an 8-bit ISA-compatible slot.
5. Apply power to the host and observe the board reset sequence.
6. Use the status output or LED indicators to detect normal startup versus a permanent error.

An error during RAM testing may leave the board reporting `0x5A` over the interface or holding an error indication in the ROM routine.

### Build the host software

The legacy makefile is `Software/pd32/makefile`. It targets an older DOS linker and Aztec C toolchain.

```text
cd Software/pd32
make unix
make rboot
make dump32
make chport
```

Build targets include:

- `unix.exe` — load and execute the Unix executable named `unix`.
- `rboot.exe` — inspect or extract files from a 1-Kbyte Unix filesystem.
- `dump32.com` / `dump32.cmd` — NS32K memory and diagnostic utilities.
- `chport.exe` — host-port utility.

The repository includes prebuilt DOS executables, object files, and source archives, but rebuilding still requires period-compatible DOS/16-bit tools.

### Boot Unix or an executable

`unix.c` expects `unixconf` to identify the host DOS disk and root filesystem. It:

1. Opens the configured Unix filesystem.
2. Validates the filesystem superblock and inode table.
3. Finds the `unix` entry in the root directory.
4. Verifies the National Semiconductor executable format.
5. Loads text, data, and BSS sections into NS32K physical memory.
6. Sets the entry context and executes the image.

The relevant host routines are:

- `INIT()` — reset and initialize the board.
- `MOVE_TO()` — write host memory to the NS32K.
- `MOVE_FROM()` — read NS32K memory to the host.
- `MOVE_ZTO()` — zero-fill NS32K memory.
- `EXEC()` — command the NS32K to execute.
- `DOIO()` — start the board communication loop.
- `UNINIT()` — release or close host resources.

The low-level transfer implementation is in `n32k.asm`.

### Bootstrap protocol

The ROM command loop recognizes:

- `R` — read memory
- `W` — write memory
- `E` — execute a loaded image

The host sends a six-byte packet containing:

| Byte field | Meaning |
|---|---|
| Packet type | `R`, `W`, or `E` |
| Transfer length | Number of bytes |
| Address | NS32K address, low and high bytes |

The `n32k.asm` implementation handles data-ready polling, interrupts, and simultaneous host/board transfer collisions. `POLL` is set to `0` in the provided source, with interrupt-controlled transfer enabled.

## Reference Materials

Hardware and software references are stored in [`reference/`](reference/):

- [DP8417/DP8419/NS32817/NS32819 reference](reference/DP8417-19,%20NS32817-19.pdf)
- [DP84412 reference](reference/DP84412%20%20DSA2IH00124281.pdf)
- [Micro Cornucopia NS32K article](reference/Micro_Cornucopia_32_Oct86.pdf)
- [NS32K useful links](reference/NS32K-useful-links.pdf)
- [Keystone PC/AT bracket datasheet](reference/Keystone%20PC%20AT%20board%20bracket%20model%209202%20--%20datasheet%20202-743470.pdf)

## License

See [`LICENSE`](LICENSE). This repository is described as public domain NS32K hardware and software.
