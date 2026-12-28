#include "int/PIC.h"
#include "int/idt.h"
void init_irq(){
  init_pic();
}