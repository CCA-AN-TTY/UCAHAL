#ifndef SPEC_H
#define SPEC_H

#if defined (__i386__)
struct gdtr{
   unsigned short limit;
  unsigned int adress;
} __attribute__ ((packed));
struct gdt{
  unsigned short limit;
  unsigned short base_1;
  unsigned char  base_2;
  unsigned char  accses_byte;
  unsigned char  flags_and_limit;
  unsigned char  base_3;
} __attribute__ ((packed));
#endif
/*
gdt in data/code segment
accses byte
byte 0: is accesed
byte 1: writable (data segment) / readable (code segment)
byte 2: Expansion Direction (data segment) / Conforming (code segment)
byte 3: 0 (data segment) / 1 (code segment) maybe used to define is this code or data segment
byte 4: 1 (both of them)
byte 5-6: Descriptor Privilege Level 
byte 7: present

THIS IS ONLY DATA AND CODE SEGMENT!

*/
extern void init_gdt();

#endif  // SPEC_H
