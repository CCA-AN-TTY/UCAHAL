org 0x7c00
bits 16
global _start
sector_c equ 0x2000
mmap_table equ 0x2004
_start:
    mov [disk_id],dl
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax

    mov ax,0x03
    int 0x10
    call e820_st
    mov ah, 0x02
    mov al, 1 ;total sectors count
    mov ch, 0 ;cylynder
    mov cl, 2 ;sector
    mov dh, 0 ;head
    mov dl, [disk_id]
    mov bx, 0x7e00
    int 0x13
    mov ah,0x0e
    mov al,'G'
    int 0x10
    jc error
    in al, 0x92
    or al, 0x02
    out 0x92, al



    jmp 0x7e00

e820_st:
  mov [sector_c],dword 0
  mov di,mmap_table
  xor ebx,ebx
  mov edx,0x534d4150
  mov eax,0xe820
  mov [es:di+20],dword 1
  mov ecx,24
  int 0x15
  cmp eax,0x534d4150
  jne short fail
  test ebx,ebx
  je short fail
  mov ah,0x0e
  mov al,'w'
  int 0x10
  jmp eloop
eloop:
  mov eax,0xe820
  mov [es:di+20],dword 1
  mov ecx,24
  int 0x15
  jc short eend ;carry is as an end of list man
  mov edx,0x534d4150
jm:
  jcxz lpend
  cmp cl,20
  jbe short ntext
  test byte [es:di+20],1
  je short lpend
ntext:
  mov ecx,[es:di+8]
  or ecx,[es:di+12]
  jz lpend
  inc dword [sector_c]
  add di,24
lpend:
  test ebx,ebx
  jne short eloop
eend:
  clc
  ret

fail:
  stc
  mov ah,0x0e
  mov al,'e'
  int 0x10
  ret
error:
  mov ah,0x0e
  mov al,'f'
  int 0x10
  hlt

disk_id: db 0
times 510-($-$$) db 0
dw 0xAA55
