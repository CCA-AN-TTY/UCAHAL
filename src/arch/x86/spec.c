#include "spec.h"
#include "memory/mem.h"
#include "hal_types.h"

__attribute__ ((always_inline)) inline void reg_snapshot(){
  core_info_t* core_info = get_core_info_ptr();
  asm volatile ("mov rax, %0" : : "r"(core_info->main_registers->rax));
  asm volatile ("mov rbx, %0" : : "r"(core_info->main_registers->rbx));
  asm volatile ("mov rcx, %0" : : "r"(core_info->main_registers->rcx));
  asm volatile ("mov rdx, %0" : : "r"(core_info->main_registers->rdx));


  return;
}
