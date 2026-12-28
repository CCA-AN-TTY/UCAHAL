#include "int/idt.h"
#include "hal_api.h"
extern void isr_0();
extern void isr_1();
extern void isr_2();
extern void isr_3();
extern void isr_4();
extern void isr_5();
extern void isr_6();
extern void isr_7();
extern void isr_8();
extern void isr_9();
extern void isr_10();
extern void isr_11();
extern void isr_12();
extern void isr_13();
extern void isr_14();
extern void isr_15();
extern void isr_16();
extern void isr_17();
extern void isr_18();
extern void isr_19();
extern void isr_20();
extern void isr_21();

void init_isr(){
  idt_set_gate((unsigned int)isr_0 ,0x08,INT , 0);
  idt_set_gate((unsigned int)isr_1 ,0x08,INT , 1);
  idt_set_gate((unsigned int)isr_2 ,0x08,INT , 2);
  idt_set_gate((unsigned int)isr_3 ,0x08,TRAP, 3);
  idt_set_gate((unsigned int)isr_4 ,0x08,TRAP, 4);
  idt_set_gate((unsigned int)isr_5 ,0x08,INT , 5);
  idt_set_gate((unsigned int)isr_6 ,0x08,INT , 6);
  idt_set_gate((unsigned int)isr_7 ,0x08,INT , 7);
  idt_set_gate((unsigned int)isr_8 ,0x08,TRAP, 8);
  idt_set_gate((unsigned int)isr_9 ,0x08,INT , 9);
  idt_set_gate((unsigned int)isr_10,0x08,INT ,10);
  idt_set_gate((unsigned int)isr_11,0x08,INT ,11);
  idt_set_gate((unsigned int)isr_12,0x08,INT ,12);
  idt_set_gate((unsigned int)isr_13,0x08,INT ,13);
  idt_set_gate((unsigned int)isr_14,0x08,INT ,14);
  idt_set_gate((unsigned int)isr_15,0x08,INT ,15);
  idt_set_gate((unsigned int)isr_16,0x08,INT ,16);
  idt_set_gate((unsigned int)isr_17,0x08,INT ,17);
  idt_set_gate((unsigned int)isr_18,0x08,TRAP,18);
  idt_set_gate((unsigned int)isr_19,0x08,INT ,19);
  idt_set_gate((unsigned int)isr_20,0x08,INT ,20);
  idt_set_gate((unsigned int)isr_21,0x08,INT ,21);
};
void flt_isr(regs* registers){
  if(registers->num>31){
    return; 
  }

  console_putln("ISR HANDLE. INTERRUPT NUM");
  console_puthex(registers->num);


}