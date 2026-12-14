#ifndef S_TRAP_H
#define S_TRAP_H

typedef struct context {
  unsigned int ra;
  unsigned int sp;
  unsigned int s0;
  unsigned int s1;
  unsigned int s2;
  unsigned int s3;
  unsigned int s4;
  unsigned int s5;
  unsigned int s6;
  unsigned int s7;
  unsigned int s8;
  unsigned int s9;
  unsigned int s10;
  unsigned int s11;
} __attribute__((packed)) context;

extern __attribute__((always_inline)) inline void s_trap();

#endif  // S_TRAP_H
