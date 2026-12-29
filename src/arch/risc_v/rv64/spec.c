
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
      "sd a0,  0(%[p])\n"
      "sd a1,  8(%[p])\n"
      "sd a2, 16(%[p])\n"
      "sd a3, 24(%[p])\n"
      "sd a4, 32(%[p])\n"
      "sd a5, 40(%[p])\n"
      "sd a6, 48(%[p])\n"
      "sd a7, 56(%[p])\n"
      "sd ra, 64(%[p])\n"
      "sd sp, 72(%[p])\n"
      :
      : [p] "r"(core_info->main_registers)
      : "memory", "a0", "a1", "a2", "a3", "a4", "a5", "a6", "a7", "ra");
}
__attribute__((always_inline)) inline void reg_load() {
  core_info_t* core_info = get_core_info_ptr();
  asm volatile(
      "ld a0,  0(%[p])\n"
      "ld a1,  8(%[p])\n"
      "ld a2, 16(%[p])\n"
      "ld a3, 24(%[p])\n"
      "ld a4, 32(%[p])\n"
      "ld a5, 40(%[p])\n"
      "ld a6, 48(%[p])\n"
      "ld a7, 56(%[p])\n"
      "ld ra, 64(%[p])\n"
      :
      : [p] "r"(core_info->main_registers)
      : "memory", "a0", "a1", "a2", "a3", "a4", "a5", "a6", "a7", "ra");
  asm volatile(
      "ld t0, 72(%[p])\n"
      "mv sp, t0\n"
      :
      : [p] "r"(core_info->main_registers)
      : "t0", "memory");
}

__attribute__((always_inline)) inline void reg_abi_snapshot(abi_arg_t* abi_arg) {
  core_info_t* core_info = get_core_info_ptr();
  asm volatile(
      "sd a0,  0(%[p])\n"
      "sd a1,  8(%[p])\n"
      "sd a2, 16(%[p])\n"
      "sd a3, 24(%[p])\n"
      "sd a4, 32(%[p])\n"
      "sd a5, 40(%[p])\n"
      "sd a6, 48(%[p])\n"
      "sd a7, 56(%[p])\n"
      :
      : [p] "r"(abi_arg)
      : "memory", "a0", "a1", "a2", "a3", "a4", "a5", "a6", "a7", "ra");
}
void init_spec() {
  console_putln("BALLOC");
  main_registers_t* main_registers = balloc(sizeof(main_registers_t));
  console_putln("CORE INFO PTR");
  core_info_t* core_info = get_core_info_ptr();
  console_putln("MAIN REGISTERS REGISTER");
  core_info->main_registers = main_registers;
}

inline void set_stack_top(reg_t new_stack_top,reg_t old_stack_top) {
  memcpy((void*)(new_stack_top-STACK_SIZE),(const void*)((uintn_t)old_stack_top-STACK_SIZE),STACK_SIZE);
  reg_t stack_offset;
  reg_t pre_call_stack;
  asm volatile ("mv %0,sp" : "=r" (stack_offset) :: "memory");
  asm volatile ("mv %0,tp" : "=r" (pre_call_stack) :: "memory");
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