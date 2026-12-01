.section .text
.extern hal_init
#.extern _hal_init for mac (if I understood it correctly)
#Reason: https://developer.apple.com/forums/thread/775650
.globl _start

_start:
  mv t0,a0

  la t0,is_main
  lw t2,0(t0)
  li t1,1
  beq t2,t1,second_hart

  la sp,_stack_top
  
  li t3,1
  sw t3,0(t0)
  
  j hal_init

second_hart:
  wfi
  j second_hart

.section .data
  is_main: .word 0x00

.section .bss
.align 8
.space 4096
_stack_top: