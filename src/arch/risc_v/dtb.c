/*
*
* THIS FILE IS ON RELEASE STATE. CHANGES OCCUR RARELY.
* CONTRIBUTORS:
* <UCAHAL's main developer>
*
*/
#include "dtb.h"
#include "aag_drivers/pcie/pcie.h"
#include "hal_api.h"
#include "memory/mem.h"
#include "sbi/uart.h"
#include "smoldtb.h"
static void* copy_get_dtb(uint32_t* dtb) {
  if (be32(dtb[0]) != MAGIC) {
    return NULL;
  }
  uint32_t totalsize = be32(dtb[1]);
  void* dt = balloc(totalsize);
  for (uintn_t i = 0; i < totalsize; i++) {
    ((uint8_t*)dt)[i] = ((uint8_t*)dtb)[i];
  }
  uint8_t* dtb_addr = (uint8_t*)dtb;
  for (uintn_t i = 0; i < totalsize; i++) {
    dtb_addr[i] = 0;
  }
  return (void*)dt;
}




void init_parse(tsmp_t dtb) {
  void* copy_dtb = copy_get_dtb((uint32_t*)dtb);

  dtb_ops ops = {.malloc = balloc, .free = bfree, .on_error = console_putln};

  if (!dtb_init((uintn_t)copy_dtb, ops)) {
    console_putln("ERROR COULDN\'T INIT DTB PARSING");
    while (1) {
      asm volatile("wfi");
    }
  }

  dtb_node* node = dtb_find("soc");
  dtb_node* serial = dtb_find_child(node, "serial");
  dtb_prop* serial_prop = dtb_find_prop(serial, "reg");

  #if (__riscv_xlen == 64)
    uart_base = be64(((uintn_t*)serial_prop->data)[0]);
  #elif (__riscv_xlen == 32)
    uart_base = be32(((uintn_t*)serial_prop->data)[0]);
  #endif
  console_putln("UART BASE");
  console_puthex(uart_base);

  dtb_node* pci = dtb_find_child(node, "pci");
  if(pci){
    dtb_prop* pci_prop = dtb_find_prop(pci, "reg");
    #if (__riscv_xlen == 64)
      ecam = be64(((uintn_t*)pci_prop->data)[0]);
    #elif (__riscv_xlen == 32)
      ecam = be32(((uintn_t*)pci_prop->data)[0]);
    #endif
    init_pcie(); //WIP
  }


}

static int str_sim(const char* one, const char* two) {
  uintptr_t i = 0;
  while (one[i] != '\0' || two[i] != '\0') {
    if (one[i] != two[i]) {
      return 0;
    }
    i++;
  }
  return 1;
}


void set_memory(boot_info_t* boot_info) {
  dtb_node* node = dtb_find("memory");
  uintn_t start_addr, memory_length;
  dtb_prop* property = dtb_find_prop(node, "reg");
  #if (__riscv_xlen == 64)
    start_addr = be64(((uintn_t*)property->data)[0]);
    memory_length = be64(((uintn_t*)property->data)[1]);
  #elif (__riscv_xlen == 32)
    start_addr = be32(((uintn_t*)property->data)[0]);
    memory_length = be32(((uintn_t*)property->data)[1]);
  #endif

  console_putln("MMAP INIT");
  malign(BIT_LEN >> 2);

  boot_info->memory_topology_len = 3;
  malign(BIT_LEN >> 2);

  memory_info_t** memory_info = balloc(sizeof(memory_info_t*) * boot_info->memory_topology_len);
  memory_info_t* memory_info_mmio = balloc(sizeof(memory_info_t));
  memory_info_mmio->base_addr = 0x0;
  memory_info_mmio->len = start_addr;
  memory_info_mmio->type = memory_mmio;
  memory_info[0] = memory_info_mmio;

  memory_info_t* memory_info_begin = balloc(sizeof(memory_info_t));

  memory_info_begin->base_addr = start_addr;
  memory_info_begin->len = (((bptr + sizeof(memory_info_t)) - start_addr)+0xfff)&(~0xfff);
  memory_info_begin->type = memory_reserved;
  memory_info[1] = memory_info_begin;

  memory_info_t* memory_info_avail = balloc(sizeof(memory_info_t));
  memory_info_avail->base_addr = bptr;
  memory_info_avail->len = ((memory_length - memory_info[1]->len)+0xfff)&(~0xfff);
  memory_info_avail->type = memory_avail;
  memory_info[2] = memory_info_avail;

  boot_info->memory_map = memory_info;
  boot_info->core_amounts = 1;  // for now!
  boot_info->main_core = hal_get_core_id();
  boot_info->avail_mem = memory_info[2]->len;
  malign(0x1000);
  boot_info->base_addr = bptr;


  //would be better if kernel was loadable elf. but for now it's ok too.
}
