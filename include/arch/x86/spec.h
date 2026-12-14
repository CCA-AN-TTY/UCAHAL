#ifndef SPEC_H
#define SPEC_H

typedef struct {
  reg_t rax;
  reg_t rbx;
  reg_t rcx;
  reg_t rdx;
  reg_t eflags;
  reg_t cr0;
  reg_t cr2;  // cr 1 is not here, because it's a reserved register
  reg_t cr3;
  reg_t cr4;
  reg_t cr8;
  reg_t rsp;
  reg_t rbp;
  reg_t rip;
} main_registers_t;

#endif  // SPEC_H
