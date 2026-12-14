/*
*
* THIS FILE CURRENTLY UNDER WIP STATE
* DEVELOPERS WORKING ON THIS FILE:
* <UCAHAL's main developer>
*
*/

#include "mapping/mapping.h"
#include "hal_api.h"
#include "mapping/sv57.h"
#include "memory/mem.h"
int init_mapping(boot_info_t* boot_info){
  satp satp;
  asm volatile ("csrr %0,satp":"=r"(satp.raw));
  uintn_t memory_topology_len = boot_info->memory_topology_len;
  memory_info_t** memory_map = boot_info->memory_map;
  memory_info_t* temp_memory_map_struct_pointer = memory_map[0];
  uintn_t base_page_addr = (uintn_t)balloc(0x1000); 
  base_page_addr = base_page_addr>>12; 

  satp.satp_struct.ppn=base_page_addr;
  satp.satp_struct.asid=0;
  satp.satp_struct.mode=10; //sv57 for now
  //asm volatile ("csrw satp,%0"::"r"(satp.raw));

  sv_page_t page_config;
  page_config.page_struct.v=1;
  page_config.page_struct.g=1;

  console_putln("mapping");
  console_puthex(page_config.raw);

  //still a lot of work to do. 


  return 0;
}