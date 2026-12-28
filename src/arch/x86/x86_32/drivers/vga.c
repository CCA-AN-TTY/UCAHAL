#include "drivers/vga.h"
#include "drivers/port_io.h"
#include "hal_api.h"
#include "memory/mem.h"

#define VI (volatile char*)0xb8000
#define vga_width   80
#define vga_height  25
#define VGA_BUFFER_SIZE 4000

//GLOBAL VARS!
volatile unsigned short cursor_pos=0;
volatile unsigned short MemPos=0;
static volatile unsigned short exp=0;
char* kmem;
volatile char* vi=VI;
static volatile signed char layer=0;
uint8_t g_color = 0x07;
//GLOBAL VARS!

static void movcur(unsigned short pos){
  outb(0x3D4,0x0F); 
  outb(0x3D5,(unsigned char)(pos & 0xFF));
  outb(0x3D4,0x0E);
  outb(0x3D5,(unsigned char)((pos>>8) & 0xFF));
  cursor_pos=pos;
}
static inline void check_cursor_overflow(){
  if (cursor_pos>(vga_width*vga_height)){
    cursor_pos-=80;
    exp+=160;
  }
}

void console_putc(const char c){
  
  volatile unsigned short off=cursor_pos*2;
  vi[off]=c;
  vi[off+1]=g_color;
  kmem[(off+exp)]=c;
  
  kmem[(off+1+exp)]=(char)g_color;
  cursor_pos+=1;
}

static inline void zero_vmem(){
  for (unsigned short i=0;i<VGA_BUFFER_SIZE;i++){
    kmem[i]=0;
  }
  for (unsigned short k=0;k<(vga_width*vga_height);k++){
    vi[k*2]=' ';
    vi[k*2+1]=0x07;
}
}

void console_putstr(const char* st){
  check_cursor_overflow();
  volatile unsigned short i=0;
  while (st[i]!='\0'){
    console_putc(st[i]);
    i++;
    movcur(cursor_pos);
  }
}

void console_putln(const char* str){
  check_cursor_overflow();
  console_putstr(str);
  if ((cursor_pos%80)!=0){
    cursor_pos+=(80-(cursor_pos%80));
  }
  movcur(cursor_pos);
}

void console_puthex(uintn_t val) {
  const char* h = "0123456789ABCDEF";
  char s[17];
  for (int i = 0; i < 16; i++) {
    s[15 - i] = h[val & 0xF];
    val >>= 4;
  }
  s[16] = '\0';
  console_putstr("0x");
  console_putstr(s);
  if ((cursor_pos%80)!=0){
    cursor_pos+=(80-(cursor_pos%80));
  }
}

void vga_set_color(uint8_t color){
  g_color = color;
}

void console_set_color(uint8_t color) {
  if(!(color&0xf)){
    g_color = (color|(g_color&0xf));
    return;
  }

  if(color&1){
    if(color&2){
      g_color = (((color>>1)&~1)|(g_color&0xf0));
      return;
    }
    g_color&= ~0xf; //this means that we are adding black color
    return;
  }

  g_color = ((color>>1)|(g_color&0xf0));
}


int hal_console_init(){
  kmem = (uint8_t*)balloc(VGA_BUFFER_SIZE);
  movcur(0);
  MemPos=0;
  exp=0;
  return 0;
}

