#include "int/idt.h"

struct idt_gate idt[256];
struct idt_pointer idtp;

volatile void idt_set_gate(unsigned int offset,unsigned short segment,unsigned char  type,unsigned char port){
  idt[port].offset1=(offset&0xffff);
  idt[port].segment_sector=segment;
  idt[port].zeros=0;
  idt[port].type_atribute=type;
  idt[port].offset2=((offset>>16)&0xffff);
}
static inline void idt_load(){
  asm volatile("lidtl %0"::"m"(idtp));
}
static unsigned char memst(void* dest, unsigned char val, unsigned long count){ 
  if (!dest){
    return 1;
  }
  unsigned char* dest_c = (unsigned char*)dest;
  int i;
  for (i = 0; i < count; i++){
    dest_c[i] = val;
  }
  return 0;
}
volatile void idt_install(){
  idtp.limit_amount=(sizeof(struct idt_gate) * 256 - 1);
  idtp.basep=(unsigned int)(&idt[0]);
  memst(&idt[0],0,sizeof(struct idt_gate) * 256);
  idt_load();
}
