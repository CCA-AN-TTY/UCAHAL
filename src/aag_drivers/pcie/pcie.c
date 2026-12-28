/*
*
* THIS FILE CURRENTLY UNDER WIP STATE
* DEVELOPERS WORKING ON THIS FILE:
* <UCAHAL's main developer>
*
*/

#include "aag_drivers/pcie/pcie.h"
#include "aag_drivers/nvme/nvme.h"
#include "hal_api.h"
#include "memory/mem.h"


uintn_t ecam;

#define PCI_VENDOR_ID_OFF 0
#define PCI_DEVICE_ID_OFF 0x2
#define PCI_CMD_OFF 0x4
#define PCI_STATUS_OFF 0x6
#define PCI_REVISION_ID_OFF 0x8
#define PCI_CLASS_CODE_OFF 0x9
#define PCI_SUB_CLASS_CODE_OFF 0x0a
#define PCI_BASE_CLASS_CODE_OFF 0x0b
#define PCI_PROGRAMMING_INTERFACE_OFF 0x0c
#define PCI_HEADER_TYPE_OFF 0xe
#define PCI_BIST_OFF 0x0f
#define PCI_FIRST_BAR_OFF 0x10
#define PCI_CAPABILITIES_POINTER_OFF 0x34

#define PCIE_CAP_REG_ID 0x10
#define POWER_MANAGMENT_CAP_ID 0x01

//int (*spec_func_for_base_class_id)(reg_t addr)[15];


void pcie_cap(reg_t addr){
  uint16_t pcie_cap_register = REG_ACC_16(addr,2);
  uint8_t cap_version = pcie_cap_register & 0xf;
  uint8_t port_type = (pcie_cap_register>>4)& 0xf;
  uint8_t slot_implemented = (pcie_cap_register>>8)&1;
  uint8_t interrupt_message_number = (pcie_cap_register>>9)&0b11111;
  uint8_t flit_mode = pcie_cap_register>>15;

  uint32_t devices_cap_reg = REG_ACC_32(addr,4);
  uint8_t max_payload = devices_cap_reg & 0b111;
  uint8_t phantom_func_supported = (devices_cap_reg>>3)&0b11;
  uint8_t extended_tag_field_supported = (devices_cap_reg>>5)&1;  
  //TODO
}


uintn_t devices_count;
uint16_t current_bus_id = 0;
uint8_t* last_device_iteration;
uint16_t max_depth = 0;


#define PCI_PRIMARY_BUS_OFF 0x18
#define PCI_SECONDARY_BUS_OFF 0x19
#define PCI_SUBORDINATE_BUS_OFF 0x1a
#define PCI_SECONDARY_LATENCY_TIMER_OFF 0x1b
#define PCI_IO_BASE_OFF 0x1c
#define PCI_IO_LIMIT_OFF 0x1d
#define PCI_SECONDARY_STATUS_OFF 0x1e
#define PCI_MEMORY_BASE_OFF 0x20
#define PCI_MEMORY_LIMIT_OFF 0x22

typedef enum __attribute__ ((packed)){
  mass_storage  = 1,
  network  = 2,
  display  = 3,
  multimedia_device = 4,
  memory  = 5,
  bridge_device = 6,
  simple_communications  = 7,
  base_system_peryphyral = 8,
  input_device = 9,
  docking_station = 10,
  processor = 11,
  serial_bus  = 12,
  wireless  = 13,
  inteligent_io  = 14,
  satelite_communication  = 15,
  encryption_and_decryption = 16
}pci_base_class_code;



static void pcie_mass_memory_class_processing(reg_t addr){
  uint8_t sub_class_code = REG_ACC_8(addr,PCI_SUB_CLASS_CODE_OFF);
  uint8_t programming_interface = REG_ACC_8(addr,PCI_PROGRAMMING_INTERFACE_OFF);
  if (sub_class_code == 8){
    
  }
}


static inline int pcie_process_bus(reg_t addr,uint8_t multi_function){

  REG_ACC_8(addr,PCI_PRIMARY_BUS_OFF) = current_bus_id;
  REG_ACC_8(addr,PCI_SECONDARY_BUS_OFF) = (max_depth+1);
  
  console_putln("MMIO BASE");
  console_puthex(REG_ACC_16(addr,PCI_MEMORY_BASE_OFF));
  console_putln("MMIO LIMIT");
  console_puthex(REG_ACC_16(addr,PCI_MEMORY_LIMIT_OFF));

  


  return 0;
}



static int pcie_process_device(reg_t addr,uint8_t multi_function){

  uint16_t vendor_id = REG_ACC_16(addr,PCI_VENDOR_ID_OFF);
  uint16_t device_id = REG_ACC_16(addr,PCI_DEVICE_ID_OFF);
  uint16_t status = REG_ACC_16(addr,PCI_STATUS_OFF);
  uint8_t base_class_code = REG_ACC_8(addr,PCI_BASE_CLASS_CODE_OFF);
  uint8_t bist = REG_ACC_8(addr,PCI_BIST_OFF);


  uint8_t offset = REG_ACC_8(addr,PCI_CAPABILITIES_POINTER_OFF);
  uint16_t ability = REG_ACC_16(addr,offset);
  uint8_t capability_id = ability&0xff;
  uint8_t offset_for_next = (ability>>8)&0xff;


  uint32_t bar = REG_ACC_32(addr, PCI_FIRST_BAR_OFF);
  uint16_t cmd = REG_ACC_16(addr, PCI_CMD_OFF);

  REG_ACC_16(addr, PCI_CMD_OFF) = cmd & ~0x02;
  REG_ACC_32(addr, PCI_FIRST_BAR_OFF) = 0xFFFFFFFF;

  uint32_t mask = REG_ACC_32(addr, PCI_FIRST_BAR_OFF) & 0xFFFFFFF0;
  
  uint32_t size = ~mask + 1;
  uint32_t bar_addr = ecam+(256<<20);

  REG_ACC_32(addr, PCI_FIRST_BAR_OFF) = bar_addr;
  uint32_t rb = REG_ACC_32(addr, PCI_FIRST_BAR_OFF);
  REG_ACC_16(addr, PCI_CMD_OFF) = cmd;

  

  //after bar initialization, if those are not initialized
  uintn_t bus_addr = ecam+(((current_bus_id-1)<<20)|(last_device_iteration[current_bus_id-1]<<15));

  return 0;
}



void go_through_busses(reg_t addr){
  uintn_t pci_addr = addr;
  uint16_t current_iteration = 0;

  while (current_iteration < 33) {
    if(current_iteration == 32){
      last_device_iteration[current_bus_id]=0;
      console_putln("END");
      if(current_bus_id != 0){
        current_bus_id -= 1;
        current_iteration = last_device_iteration[current_bus_id];
        REG_ACC_8((ecam + ((current_bus_id << 20) | (current_iteration << 15))),PCI_SUBORDINATE_BUS_OFF) = max_depth;
        console_putln("SUB BUS NUM");
        console_puthex(max_depth);
        console_putln("CURRENT ITERATION");
        console_puthex(current_iteration);
        current_iteration+=1;
      }else{
        break;
      }
    }
    uint32_t config = ecam + ((current_bus_id << 20) | (current_iteration << 15)) ;

    uint16_t vendor_id = REG_ACC_16(config, PCI_VENDOR_ID_OFF);
    if (vendor_id == 0xFFFF || vendor_id == 0x0000) {
      current_iteration++;
      continue;
    }
    uint16_t device_id = REG_ACC_16(config, PCI_DEVICE_ID_OFF);
    uint8_t header_type=REG_ACC_8(config,PCI_HEADER_TYPE_OFF);

    console_putln("PCI");
    console_puthex(vendor_id);
    console_puthex(device_id);
    console_puthex(header_type);
    console_putln("BUS NUMBER:");
    console_puthex(current_bus_id);
    console_putln("DEV:");
    console_puthex(current_iteration);


    if(header_type&1){
      if(current_bus_id >= 0xff){
        current_iteration+=1;
        continue;
      }

      pcie_process_bus(config,(header_type>>7));
      console_putln("CURRENT ITERATION BEFORE SAVE");
      console_puthex(current_iteration);
      last_device_iteration[current_bus_id]=current_iteration;
      current_bus_id+=1;
      max_depth = current_bus_id;
      current_iteration = 0;
      console_putln("BUS NUMBER AFTER FINDING A BUS:");
      console_puthex(current_bus_id);
      console_putln("CURRENT ITERATION");
      console_puthex(current_iteration);
      continue;
    }else{
      pcie_process_device(config,(header_type>>7));
    }

    

    current_iteration+=1;



  }


}



void init_pcie(void) {
  last_device_iteration = (uint8_t*)balloc(256);
  if(!last_device_iteration){
    console_putln("ERROR. NOT ENOUGH MEMORY");
    return;
  }


  go_through_busses(ecam);
  return;
  for (uint32_t i = 0; i < 32; i++) {
    uint32_t config = ecam + (i << 12);

    uint16_t vendor_id = REG_ACC_16(config, PCI_VENDOR_ID_OFF);
    if (vendor_id == 0xFFFF || vendor_id == 0x0000) {
      continue;
    }
    uint8_t header_type=REG_ACC_8(config,PCI_HEADER_TYPE_OFF);
    uint16_t device_id = REG_ACC_16(config, PCI_DEVICE_ID_OFF);
    uint8_t base_class_code = REG_ACC_8(config,PCI_BASE_CLASS_CODE_OFF);
    uint16_t status = REG_ACC_16(config,PCI_STATUS_OFF);
    uint8_t bist = REG_ACC_8(config,PCI_BIST_OFF);
    console_putln("PCI");
    console_puthex(vendor_id);
    console_puthex(device_id);
    console_puthex(base_class_code);
    console_puthex(header_type);
    console_putln("STATUS");
    console_puthex(status);
    console_puthex(bist);



    if (device_id != 0x0007) {
      continue;
    }



    if((status&(1<<4))){
      uint8_t offset = REG_ACC_8(config,PCI_CAPABILITIES_POINTER_OFF);
      console_putln("CAPABILITIES OFFSET");
      console_puthex(offset);
      uint16_t ability = REG_ACC_16(config,offset);
      uint8_t capability_id = ability&0xff;

      uint8_t offset_for_next = (ability>>8)&0xff;

      while(true){
        console_putln("ABILITY");
        console_puthex(ability);
        ability = REG_ACC_16(config,offset_for_next);
        capability_id = ability&0xff;
        if(capability_id==0x10){
          pcie_cap(config+offset_for_next);
        }
        offset_for_next = (ability>>8)&0xff;
        console_puthex(ability);
        if(offset_for_next == 0){
          break;
        }

      }
    }


    uint32_t bar = REG_ACC_32(config, PCI_FIRST_BAR_OFF);

    uint16_t cmd = REG_ACC_16(config, PCI_CMD_OFF);
    REG_ACC_16(config, PCI_CMD_OFF) = cmd & ~0x02;

    REG_ACC_32(config, PCI_FIRST_BAR_OFF) = 0xFFFFFFFF;
    uint32_t mask = REG_ACC_32(config, PCI_FIRST_BAR_OFF) & 0xFFFFFFF0;
    uint32_t size = ~mask + 1;

    uint32_t bar_addr = 0x50000000;
    REG_ACC_32(config, PCI_FIRST_BAR_OFF) = bar_addr;

    uint32_t rb = REG_ACC_32(config, PCI_FIRST_BAR_OFF);

    REG_ACC_16(config, PCI_CMD_OFF) = cmd;




    if (rb != bar_addr) {
      console_putln("BAR REJECTED");
      return;
    }


    console_putln("BAR CONFIGED");

    

  }

  bptr -= 256; 
  last_device_iteration = (uint8_t*)0;
}