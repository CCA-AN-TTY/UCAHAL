/*
*
* THIS FILE IS ON RELEASE STATE. CHANGES OCCUR RARELY.
* CONTRIBUTORS:
* <UCAHAL's main developer>
*
*/
#include "spec.h"

#include "hal_api.h"
#include "memory/mem.h"

__attribute__((always_inline)) inline uintn_t hal_get_core_id() {
  core_info_t* core_info;
  asm volatile("mv %0,tp" : "=r"(core_info));
  return core_info->core_id;
}

__attribute__((always_inline)) inline core_info_t* get_core_info_ptr() {
  core_info_t* core_info;
  asm volatile("mv %0,tp" : "=r"(core_info)::"memory");
  return core_info;
}
//__attribute__ ((always_inline)) inline void set_core_info_ptr(core_info_t*
// core_info){
//  asm volatile ("mv tp,%0" :: "r"(&core_info) : "tp","memory");
//}

__attribute__((always_inline)) inline reg_t swap_be(reg_t swap_num) {
  reg_t res;
  asm volatile("rev8 %0,%1" : "=r"(res) : "r"(swap_num));
  return res;
}

#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
__attribute__((always_inline)) inline reg_t mem_acc(reg_t addr) { return *((reg_t*)swap_be(addr)); }
#elif __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
__attribute__((always_inline)) inline reg_t mem_acc(reg_t addr) { return *((reg_t*)addr); }
#endif
__attribute__((always_inline)) inline void reg_snapshot() {
  core_info_t* core_info = get_core_info_ptr();
  asm volatile(
      "sw a0,  0(%[p])\n"
      "sw a1,  4(%[p])\n"
      "sw a2,  8(%[p])\n"
      "sw a3, 12(%[p])\n"
      "sw a4, 16(%[p])\n"
      "sw a5, 20(%[p])\n"
      "sw a6, 24(%[p])\n"
      "sw a7, 28(%[p])\n"
      "sw ra, 32(%[p])\n"
      "sw sp, 36(%[p])\n"
      :
      : [p] "r"(core_info->main_registers)
      : "memory", "a0", "a1", "a2", "a3", "a4", "a5", "a6", "a7", "ra");
}
__attribute__((always_inline)) inline void reg_load() {
  core_info_t* core_info = get_core_info_ptr();
  asm volatile(
      "lw a0, 0(%[p])\n"
      "lw a1, 4(%[p])\n"
      "lw a2, 8(%[p])\n"
      "lw a3, 12(%[p])\n"
      "lw a4, 16(%[p])\n"
      "lw a5, 20(%[p])\n"
      "lw a6, 24(%[p])\n"
      "lw a7, 28(%[p])\n"
      "lw ra, 32(%[p])\n"
      :
      : [p] "r"(core_info->main_registers)
      : "memory", "a0", "a1", "a2", "a3", "a4", "a5", "a6", "a7", "ra");
  asm volatile(
      "lw t0, 36(%[p])\n"
      "mv sp, t0\n"
      :
      : [p] "r"(core_info->main_registers)
      : "t0", "memory");
}

__attribute__((always_inline)) inline void reg_abi_snapshot(abi_arg_t* abi_arg) {
  asm volatile(
      "sw a0,  0(%[p])\n"
      "sw a1, 4(%[p])\n"
      "sw a2, 8(%[p])\n"
      "sw a3, 12(%[p])\n"
      "sw a4, 16(%[p])\n"
      "sw a5, 20(%[p])\n"
      "sw a6, 24(%[p])\n"
      "sw a7, 28(%[p])\n"
      :
      : [p] "r"(abi_arg)
      : "memory", "a0", "a1", "a2", "a3", "a4", "a5", "a6", "a7", "ra");
}
void init_spec() {
  main_registers_t* main_registers = balloc(sizeof(main_registers_t));
  core_info_t* core_info = get_core_info_ptr();
  core_info->main_registers = main_registers;
}

inline void set_stack_top(reg_t new_stack_top,reg_t old_stack_top) {
  memcpy((void*)(new_stack_top-STACK_SIZE),(const void*)((uintn_t)old_stack_top-STACK_SIZE),STACK_SIZE);
  reg_t stack_offset;
  asm volatile ("mv %0,sp" : "=r" (stack_offset) :: "memory");
  stack_offset = (old_stack_top - (stack_offset));
  asm volatile ("mv sp, %0" :: "r"(new_stack_top-stack_offset) : "memory");
} 


inline void set_core_info_ptr(core_info_t* core_info){
  asm volatile("mv tp,%0" ::"r"(core_info) : "tp", "memory");
}

inline void halt(){
  while(1){
    asm volatile("wfi");
  }
}