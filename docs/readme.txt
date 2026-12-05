UCAHAL™ (Universal Cross-Arch Hardware Abstraction Layer)

Scope:
The UCAHAL™ is a project whose main goal is to make a standard HAL for every architecture, 
to make OS Development easier and beginner friendly. 
This project is being licensed under MIT license.
UCAHAL™'s goal is to make a universal interface to enable kernel portability across different architectures.
No matter if it's RV-64 or x86_32 or other architecture.


UCAHAL™ provides:
Unified API (hal_api.h): Single entry point for Hardware and Kernel interaction (HaKI)
Architectural abstraction layer: Handles architecture-specific registers and instruction into a simple abstracted functions.
Plug-and-play Design: Easy build and integration (Link .a file of HAL with the .a file of your kernel)

UCAHAL™ includes:
System topology: Standartized access to architecture-specific structures, such as memory_map, boot_info and etc.
Core control: Basic CPU management including core initialization, core ID retrieval, and IPI (WIP)
Early Console: A standartized text output, various data formats
Block I/O: Generic disk interface based on block reading/writing (WIP)
Support of different BSP (WIP)

SUPPORTED:
  RISC-V 64-bit (rv64gc) (Little endian)
  RISC-V 32-bit (rv32gc) (Little endian)


IN PROGRESS:
  x86_32

ROADMAP:
  x86_64
  AArch64 (ARM64)
  LoongArch64
  AArch32 (ARM32)
  PowerPC64 (Big-endian)
  MIPS64el
  SPARC64 (Big-endian)

FUTURE:
  s390x
  M68k
  SH4   

THIS PROJECT IS IN WORK IN PROGRESS (W.I.P.) STATE!

copyright (c) 2026 Main Developer of an UCAHAL