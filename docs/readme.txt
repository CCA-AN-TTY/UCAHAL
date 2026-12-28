UCAHAL™ (Universal Cross-Arch Hardware Abstraction Layer)

UCAHAL™ - One kernel. Any architecture

Scope:
UCAHAL™ defines a universal standard for hardware abstraction layer, decoupling the kernel from the underlying CPU architecture.
It eliminates the boilerplate of an OSDev, making OS developer's life easier and less painful.
This project is being licensed under Apache 2.0 license.
UCAHAL™'s goal is to make a universal interface to enable kernel portability across different architectures.
No matter if it's RV-64 or x86_32 or other architecture.


UCAHAL™ provides:
Unified API (hal_api.h): Single entry point for Hardware and Kernel interaction (HaKI)
Architectural abstraction layer: Handles architecture-specific registers and instruction into a simple abstracted functions.
Plug-and-play Design: Easy build and integration (Link .a file of HAL with the .a file of your kernel)

UCAHAL™ includes:
System topology: Standardized access to architecture-specific structures, such as memory_map, boot_info and etc.
Core control: Basic CPU management including core initialization, core ID retrieval, and IPI (WIP)
Early Console: A standardized text output, various data formats
Block I/O: Generic disk interface based on block reading/writing (WIP)
Support of different BSP (WIP)

SUPPORTED:
  RISC-V 64-bit (rv64gc) (Little endian)
  RISC-V 32-bit (rv32gc) (Little endian)
  x86_32 (EARLY VERSION! WIP!)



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

SUPPORTED BSP:
  sifive_fu540 (temporary frozen)
  milkv_duo (temporary frozen)
  virt 

  BIOS (x86_32)

THIRD PARTY ACKNOWLEDGMENTS:
  See Third-Party-Notices.txt in docs/ folder

How to clone it?:
  run this command: git clone --recurse-submodules https://github.com/CCA-AN-TTY/UCAHAL



THIS PROJECT IS IN WORK IN PROGRESS (W.I.P.) STATE!

copyright (c) 2026 Main Developer of an UCAHAL (CCA-AN-TTY)
