# PD32

![PD32 assembled board](PD32-FRONT.jpg)

**PD32** is a public-domain NS32K single-board computer card for an 8-bit PC/ISA host. The repository contains the KiCad schematics and PCB, fabrication files, PAL logic equations, bootstrap ROM source, host software, and construction photographs.

## Micro Cornucopia Article Review

The October 1986 *Micro Cornucopia* NS32K article is a useful historical implementation guide for this project: it describes the architecture and working methods behind an NS32016-based coprocessor card that communicates with an IBM PC through a parallel ISA interface. The PD32 design follows that model closely, with a bootstrap ROM that initializes the CPU and DRAM, switches RAM into low memory, and implements read, write, and execute packets for the host. The article's original 1986 context also explains the retained 16-bit NS32K-era assembly, 27256 EPROM, DP8419 DRAM control, PAL decoding, and period DOS host software. It is a practical engineering reference rather than a complete modern build manual: the article includes legacy part details and tooling assumptions, while the repository supplies the schematics, Gerbers, PAL equations, ROM, host sources, BOM, and photographs needed to reconstruct and validate the hardware today.

## What It Is

The board is built around the National Semiconductor NS32K family:
