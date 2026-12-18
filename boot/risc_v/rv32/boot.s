.section .text
.extern hal_init
#.extern _hal_init for mac (if I understood it correctly)
#Reason: https://developer.apple.com/forums/thread/775650
.globl _start
.globl _stack_top
.align 8
_start:  
  la t3,is_main
  lr.d t0,0(t3)
  li t1,1
  sub t0,t0,t1
  
  and a1,a1,t0

  la sp,_stack_top
  sc.d t1,t0,0(t3)
  bnez t1, _start 
  j hal_init




.section .data
  is_main: .dword 0x00

.section .bss
.align 8
.space 0x2000
_stack_top: