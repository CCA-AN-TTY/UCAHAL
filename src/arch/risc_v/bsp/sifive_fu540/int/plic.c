/*
*
* THIS FILE CURRENTLY UNDER WIP STATE
* DEVELOPERS WORKING ON THIS FILE:
* <UCAHAL's main developer>
*
*/

#include "int/plic.h"

#include "hal_types.h"
#include "sbi/uart.h"

__attribute__((always_inline)) inline static void set_priority(unsigned int irq, unsigned char priority) { *(volatile unsigned int*)(PLIC_PRIORITY + (irq << 2)) = priority; }

__attribute__((always_inline)) inline static void enable_irq(reg_t hart, unsigned int irq) {
  volatile unsigned int* reg = (unsigned int*)PLIC_ENABLE(hart);
  *reg = *reg | (1 << irq);
}

__attribute__((always_inline)) inline static void thhold_en(reg_t hart) { *(volatile unsigned int*)PLIC_THRESHOLD(hart) = 0; }

__attribute__((always_inline)) inline static unsigned int claim(reg_t hart) { return *(volatile unsigned int*)PLIC_CLAIM(hart); }

__attribute__((always_inline)) inline static void complete(reg_t hart, unsigned int irq) { *(volatile unsigned int*)PLIC_CLAIM(hart) = irq; }

void init_plic(reg_t hart) {
  set_priority(UART_IRQ, 1);
  enable_irq(hart, UART_IRQ);
  thhold_en(hart);
}

void isr(reg_t hart) {
  unsigned int irq = claim(hart);
  switch (irq) {
    case UART_IRQ:

      console_isr();

      break;
    default:
      break;
  }

  complete(hart, irq);
}
