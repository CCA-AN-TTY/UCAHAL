#ifndef IDT_H
#define IDT_H

#define TRAP 0x8f
#define INT 0x8e

#define KERNEL_CODE 0x08
#define KERNEL_DATA 0x10
volatile extern void idt_install();
volatile extern void idt_set_gate(unsigned int  offset,unsigned short  segment,unsigned char type,unsigned char port);

struct    task_gate{
  unsigned short zeros1;
  unsigned short segment;
  unsigned char  zeros2;
  unsigned char  flags;
  unsigned short zeros3;
} __attribute__((packed)) ; 

struct    idt_gate{
  unsigned short offset1;
  unsigned short segment_sector;
  unsigned char  zeros;
  unsigned char  type_atribute;
  unsigned short offset2;
} __attribute__((packed))  ;

struct    idt_pointer{
  unsigned short limit_amount;
  unsigned int   basep;
} __attribute__((packed)) ;

typedef struct  __attribute__((packed)) regs
{
    unsigned int gs, fs, es, ds; 
    unsigned int edi, esi, ebp, esp, ebx, edx, ecx, eax; 
    unsigned int num, status;
    unsigned int eip, cs, eflags, useresp, ss;   /* pushed by the processor automatically */ 
}regs;
#endif //IDT_H