#include "hal_api.h"
#include "memory/mem.h"
#include "pg_32.h"

#define CR0_PG (1<<31)

int enable_pg_32(){
  reg_t cr0;
  asm volatile ("mov %0,cr0" :"=r"(cr0));
  cr0|= CR0_PG;
  asm volatile ("mov cr0,%0" ::"r"(cr0));

  return 0;
  //WIP
}