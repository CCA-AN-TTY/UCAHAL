/*
*
* THIS FILE CURRENTLY UNDER WIP STATE
* DEVELOPERS WORKING ON THIS FILE:
* sphinx_no1
*
*/
#include "hal_api.h"
#include "arch/risc_v/dtb.h"

void test_dtb_core_list(void) {
  struct core_list* cores = core_list_dtb();
  if (cores == NULL || cores->count != 2) {
    console_putln("FAIL: expected 2 CPU harts");
    while (1) {
      asm volatile("wfi");
    }
  }

  bool found_hart_0 = false;
  bool found_hart_1 = false;
  for (uintn_t i = 0; i < cores->count; i++) {
    if (cores->harts[i] == 0) {
      found_hart_0 = true;
    } else if (cores->harts[i] == 1) {
      found_hart_1 = true;
    }
  }
  if (!found_hart_0 || !found_hart_1) {
    console_putln("FAIL: unexpected CPU hart IDs");
    while (1) {
      asm volatile("wfi");
    }
  }

  console_putln("PASS: found hart IDs 0 and 1");
}
