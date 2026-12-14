org 0x7e00
bits 16
global NBOOT2
NBOOT2:
  mov [disk],dl
  xor ax,ax
  mov es,ax
  mov ah, 0x02         
  mov al, 1            
  mov ch, 0            
  mov cl, 3            
  mov dh, 0            
  mov dl, [disk]
  mov bx, 0x1000
  int 0x13
  mov ah,0x0e
  mov al,byte [0x2000]
  add al,48
  int 0x10
  code_seg equ 0x08
  data_seg equ 0x10
  lgdt[gdt_descriptor]
  mov eax,cr0
  or eax,1
  mov cr0,eax

  jmp code_seg:start_pm

gdt_tbl_start:
  gdt_null:
    dd 0x0
    dd 0x0
  gdt_code:
    dq 0x00cf9a000000ffff
  gdt_data:
    dq 0x00cf92000000ffff
gdt_tbl_end:

gdt_descriptor:
  dw gdt_tbl_end-gdt_tbl_start-1
  dd gdt_tbl_start
disk:
 db 0
 
bits 32
start_pm:
  mov ax,0x10
  mov ds,ax
  mov ss,ax
  mov gs,ax
  mov fs,ax
  mov ebp,0x3fffff
  mov esp,ebp
  mov edi,0xb8000
  mov al,'H'
  mov ah,0x10
  stosw
  jmp 0x08:0x100000
ms:
  db "hello",0


times 512-($-$$) db 0
