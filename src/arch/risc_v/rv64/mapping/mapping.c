/*
*
* THIS FILE CURRENTLY UNDER WIP STATE
* DEVELOPERS WORKING ON THIS FILE:
* <UCAHAL's main developer>
*
*/

#include "mapping/mapping.h"
#include "hal_api.h"
#include "mapping/sv39.h"
#include "memory/mem.h"
int init_mapping(uint8_t multi_mapping_enabled,reg_t opaque,boot_info_t* boot_info){
  if(!opaque){
    if(!multi_mapping_enabled){
      //should check for backward compability.
      //The main core should use the lowest sv mapping, to follow backward compability with other cores. 
      //If the multi mapping is enabled and one core have sv57 and other sv48, there will be no problem, due to the sv's bacakward compabiliity
      asm volatile ("csrw satp,%0"::"r"(boot_info->main_core_paging_register_value));
      asm volatile ("sfence.vma" ::: "memory");
      return 2;
    }
  }
  satp satp;
  asm volatile ("csrr %0,satp":"=r"(satp.raw));
  uintn_t base_page_addr = (uintn_t)balloc(0x1000); 
  base_page_addr = base_page_addr>>12; 

  satp.satp_struct.ppn=base_page_addr;
  satp.satp_struct.asid=0;
  satp.satp_struct.mode=8; //sv39 for now
  asm volatile ("csrw satp,%0"::"r"(satp.raw));
  asm volatile ("sfence.vma" ::: "memory");

  sv_page_t page_config;
  page_config.page_struct.v=1;
  page_config.page_struct.g=1;

  console_putln("mapping");
  console_puthex(page_config.raw);

  if(opaque){
    boot_info->main_core_paging_register_value = satp.raw;
  }



  return 0;
}