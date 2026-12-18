#ifndef SPEC_H
#define SPEC_H

#include "hal_types.h"

typedef struct __attribute__((aligned(64))) {
  reg_t a0;
  reg_t a1;
  reg_t a2;
  reg_t a3;
  reg_t a4;
  reg_t a5;
  reg_t a6;
  reg_t a7;
  reg_t ra;
  reg_t sp;
} main_registers_t;

typedef struct __attribute__((aligned(64))) {
  reg_t a0;
  reg_t a1;
  reg_t a2;
  reg_t a3;
  reg_t a4;
  reg_t a5;
  reg_t a6;
  reg_t a7;
} abi_arg_t;



typedef struct core_info_t core_info_t;

extern __attribute__((always_inline)) inline void reg_snapshot();
extern __attribute__((always_inline)) inline void reg_abi_snapshot(abi_arg_t* abi_arg);
extern __attribute__((always_inline)) inline uintn_t hal_get_core_id();
extern __attribute__((always_inline)) inline core_info_t* get_core_info_ptr();
extern __attribute__ ((always_inline, noreturn)) void set_stack_top(reg_t _stack_top);

extern void init_spec();

#endif  // SPEC_H