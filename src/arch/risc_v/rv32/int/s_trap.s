.globl s_trap
.globl switch_context
.align 8
.macro ctx_sv base
  sw ra,0(\base)
  sw sp,0x4(\base)
  sw s0,0x8(\base)
  sw s1,0xb(\base)
  sw s2,0x10(\base)
  sw s3,0x14(\base)
  sw s4,0x18(\base)
  sw s5,0x1b(\base)
  sw s6,0x20(\base)
  sw s7,0x24(\base)
  sw s8,0x28(\base)
  sw s9,0x2b(\base)
  sw s10,0x30(\base)
  sw s11,0x34(\base)
.endm

.macro ctx_ld base
  lw ra,0(\base)
  lw sp,0x4(\base)
  lw s0,0x8(\base)
  lw s1,0xb(\base)
  lw s2,0x10(\base)
  lw s3,0x14(\base)
  lw s4,0x18(\base)
  lw s5,0x1b(\base)
  lw s6,0x20(\base)
  lw s7,0x24(\base)
  lw s8,0x28(\base)
  lw s9,0x2b(\base)
  lw s10,0x30(\base)
  lw s11,0x34(\base)
.endm

.align 8
s_trap:
  csrr a0,sepc
  csrr a1,scause
  csrr a2,stval

  call trap_hand

  csrw sepc,a0
  sret

.align 8
switch_context:
  ctx_sv a0 #old one
  ctx_ld a1 #new one
  jr ra