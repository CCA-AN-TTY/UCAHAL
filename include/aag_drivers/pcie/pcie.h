#ifndef PCIE_H
#define PCIE_H

/*
 *
 * Copyright (c) 2026 CCA-AN-TTY (UCAHAL's main developer)
 *
 */

#include "hal_types.h"
#define REG_ACC_8(addr, off)  (*(volatile uint8_t*)((addr) + (off)))
#define REG_ACC_16(addr, off) (*(volatile uint16_t*)((addr) + (off)))
#define REG_ACC_32(addr, off) (*(volatile uint32_t*)((addr) + (off)))
#define REG_ACC_64(addr, off) (*(volatile uint64_t*)((addr) + (off)))

extern reg_t ecam;
extern void init_pcie();
#endif  // PCIE_H
