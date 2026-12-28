[extern flt_isr]
global isr_0
global isr_1
global isr_2
global isr_3
global isr_4
global isr_5
global isr_6
global isr_7
global isr_8
global isr_9
global isr_10
global isr_11
global isr_12
global isr_13
global isr_13
global isr_14
global isr_15
global isr_16
global isr_17
global isr_18
global isr_19
global isr_20
global isr_21

isr_0:
  cli
  push byte 0
  push byte 0
  jmp isr_stb
  
isr_1:
  cli
  push byte 0
  push byte 1
  jmp isr_stb
  
isr_2:
  cli
  push byte 0
  push byte 2
  jmp isr_stb
  
isr_3:
  cli
  push byte 0
  push byte 3
  jmp isr_stb
  
isr_4:
  cli
  push byte 0
  push byte 4
  jmp isr_stb
  
isr_5:
  cli
  push byte 0
  push byte 5
  jmp isr_stb
  
isr_6:
  cli
  push byte 0
  push byte 6
  jmp isr_stb

isr_7:
  cli
  push byte 0
  push byte 7
  jmp isr_stb

isr_8:
  cli
  push byte 8
  jmp isr_stb
  
isr_9:
  cli
  push byte 0
  push byte 9
  jmp isr_stb
  
isr_10:
  cli
  push byte 10
  jmp isr_stb

isr_11:
  cli
  push byte 11
  jmp isr_stb

isr_12:
  cli
  push byte 0
  jmp isr_stb
  
isr_13:
  cli
  push byte 13
  jmp isr_stb
  
isr_14:
  cli
  push byte 14
  jmp isr_stb
  
isr_15:
  cli
  push byte 0
  push byte 15
  jmp isr_stb
  
isr_16:
  cli
  push byte 0
  push byte 16
  jmp isr_stb
  
isr_17:
  cli
  push byte 17
  jmp isr_stb
  
isr_18:
  cli
  push byte 0
  push byte 18
  jmp isr_stb

isr_19:
  cli
  push byte 0
  push byte 19
  jmp isr_stb

isr_20:
  cli
  push byte 0
  push byte 20
  jmp isr_stb
  
isr_21:
  cli
  push byte 21
  jmp isr_stb


isr_stb:
  pusha
  push ds
  push es
  push fs
  push gs
  mov ax,ds
  push eax
  mov ax,0x10
  mov ds,ax
  mov es,ax
  mov fs,ax
  mov gs,ax
  mov eax,esp
  push eax
  mov eax,flt_isr
  call eax
  pop eax
  pop gs
  pop fs
  pop es
  pop ds
  popa
  add esp, 8	                  
  iret	