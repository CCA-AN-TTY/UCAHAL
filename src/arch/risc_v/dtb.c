/*
*
* THIS FILE IS ON RELEASE STATE. CHANGES OCCUR RARELY.
* CONTRIBUTORS:
* UCAHAL's main developer
* sphinx-no1
*
*/
#include "dtb.h"
#include "aag_drivers/pcie/pcie.h"
#include "hal_api.h"
#include "memory/mem.h"
#include "sbi/uart.h"
#include "smoldtb.h"

#if defined(DTB_CORE_LIST_TEST)
extern void test_dtb_core_list(void);
#endif

static uintn_t dtb_get_val(dtb_prop* property,uintn_t size,uintn_t offset){
  uintn_t return_val;
  if(size == 1){
    return_val = be32(((uint32_t*)property->data)[0 + offset]);
  }else if(size == 2){
    return_val = (((uint64_t)be32(((uint32_t*)property->data)[0 + (offset<<1)])) << 32) | (be32(((uint32_t*)property->data)[1 + (offset<<1)]));
  }
  return return_val;
}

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

static int is_cpu_node(dtb_node* node) {
  const char* name = node->name;
  return name != NULL && name[0] == 'c' && name[1] == 'p' &&
         name[2] == 'u' && name[3] == '@';
}

struct core_list* core_list_dtb(void) {
  dtb_node* cpus = dtb_find("cpus");
  if (cpus == NULL) {
    console_putln("ERROR CPU NODE NOT FOUND");
    return NULL;
  }

  size_t count = 0;
  for (dtb_node* cpu = dtb_get_child(cpus); cpu != NULL; cpu = dtb_get_sibling(cpu)) {
    if (is_cpu_node(cpu)) {
      count++;
    }
  }

  if (count > ((size_t)-1 - sizeof(struct core_list)) / sizeof(reg_t)) {
    console_putln("ERROR CPU LIST SIZE OVERFLOW");
    return NULL;
  }

  struct core_list* cores = balloc(sizeof(*cores) + count * sizeof(reg_t));
  cores->count = (uintn_t)count;

  size_t index = 0;
  for (dtb_node* cpu = dtb_get_child(cpus); cpu != NULL; cpu = dtb_get_sibling(cpu)) {
    if (!is_cpu_node(cpu)) {
      continue;
    }

    dtb_prop* reg = dtb_find_prop(cpu, "reg");
    size_t cell_count = dtb_get_addr_cells_for(cpu);
    smoldtb_value hartid;
    if (reg == NULL || cell_count == 0 || cell_count > 2 ||
        dtb_read_prop_1(reg, cell_count, &hartid) != 1) {
      console_putln("ERROR INVALID CPU REG PROPERTY");
      return NULL;
    }
    cores->harts[index++] = (reg_t)hartid;
  }

  return cores;
}

typedef struct __attribute__ ((packed)){
  uintn_t base_addr;
  uintn_t len;
  const char* name;
  const char* compatable;
}dtb_dev_struct;


void init_parse(tsmp_t dtb) {
  void* copy_dtb = copy_get_dtb((uint32_t*)dtb);

  dtb_ops ops = {.malloc = balloc, .free = bfree, .on_error = console_putln};

  if (!dtb_init((uintn_t)copy_dtb, ops)) {
    console_putln("ERROR COULDN\'T INIT DTB PARSING");
    while (1) {
      asm volatile("wfi");
    }
  }

#if defined(DTB_CORE_LIST_TEST)
  test_dtb_core_list();
#endif

  dtb_node* node = dtb_find("soc");
  dtb_node* serial = dtb_find_child(node, "serial");
  dtb_prop* serial_prop = dtb_find_prop(serial, "reg");

  uintn_t size = dtb_get_size_cells_for(serial);
  console_putln("CELLS SIZE");
  console_puthex(size);

  uart_base = dtb_get_val(serial_prop,size,0);
  console_putln("UART BASE");
  console_puthex(uart_base);

  dtb_node* pci = dtb_find_child(node, "pci");
  size = dtb_get_size_cells_of(pci);
  if(pci){
    dtb_prop* pci_prop = dtb_find_prop(pci, "reg");
    ecam = dtb_get_val(pci_prop,size,0);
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
  struct core_list* core_list = core_list_dtb(); 

  boot_info->core_amounts = core_list->count;

  uintn_t start_addr, memory_length;
  uintn_t size = dtb_get_size_cells_for(node);
  dtb_prop* property = dtb_find_prop(node, "reg");
  start_addr = dtb_get_val(property,size,0);
  memory_length = dtb_get_val(property,size,1);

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
