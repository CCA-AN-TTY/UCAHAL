.globl s_trap
.align 8

s_trap:
  csrr a0,sepc
  csrr a1,scause
  csrr a2,stval

  call trap_hand

  csrw sepc,a0
  sret