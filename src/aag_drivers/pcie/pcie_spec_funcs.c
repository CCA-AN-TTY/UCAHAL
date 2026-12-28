/*
*
* THIS FILE CURRENTLY UNDER WIP STATE
* DEVELOPERS WORKING ON THIS FILE:
* <UCAHAL's main developer>
*
*/

#include "aag_drivers/pcie/pcie_spec_funcs.h"
#include "aag_drivers/pcie/pcie.h"
#include "hal_api.h"

int pci_msi_cap_spec_func(reg_t addr){
  
}

#define PCI_POWER_CAP_INFO_PART_OFF 0x2
#define PCI_VERSION_MASK 0b111
#define PCI_PME_CLOCK_MASK (1<<3) // must be hardwired to 0b in PCIe
#define PCI_IMMEDIATE_READINESS_ON_RETURN_TO_D0_MASK (1<<4)
#define PCI_DEVICE_SPECIFIC_INITIALISATION_MASK (1<<5)
#define PCI_AUX_CURRENT_MASK ((0b111)<<6)
#define PCI_D1_SUPPORT_MASK (1<<9)
#define PCI_D2_SUPPORT_MASK (1<<10)
#define PCI_PME_SUPPORT_MASK ((0b11111)<<11)

typedef struct __attribute__ ((packed)){
  uint8_t version :3;
  uint8_t d_type_support :2; // d0, d1 , d2 or d3
  uint8_t padding :3;
}pci_power_cap_info;


int pci_power_cap_spec_func(reg_t addr){
  uint16_t pci_power_cap_num = REG_ACC_16(addr,PCI_POWER_CAP_INFO_PART_OFF);
  
}

int base_system_peryphyral_spec_func(reg_t addr){
  
}