#include "hal_api.h"
#include "int/irq.h"
#include "int/isr.h"
#include "int/idt.h"

void hal_trap_init(reg_t core_id, uint8_t secondary_core){
  idt_install();
  init_irq();
  init_isr();
}
