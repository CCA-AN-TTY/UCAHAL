section .multiboot2
.multiboot2_start:
  align 8
  dd 0xe85250d6
  dd 0x0
  dd .multiboot2_end - .multiboot2_start
  dd -(0xe85250d6 + 0 + (.multiboot2_end - .multiboot2_start))

  dw 0x6
  dw 0x0
  dd 0x8

  dw 0
  dw 0
  dd 8
.multiboot2_end:

section .text
extern hal_init
_start:
  mov ebp, 0x1fffff
  mov esp, ebp
  push ebx
  push 0
  call hal_init


