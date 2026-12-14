/*
*
* THIS FILE CURRENTLY UNDER WIP STATE
* DEVELOPERS WORKING ON THIS FILE:
* <UCAHAL's main developer>
*
*/

#include "hal_api.h"
#include "ui/ui.h"

uint16_t width = 80;
uint16_t height = 60;


inline void move_cursor_pos(uintn_t x, uintn_t y){
  if(!x | !y){
    console_putln("ERROR, INVALID ARGUMENT");
    return;
  }
  uint8_t buffer_size = 8;
  uintn_t rx = 0 ,ry = 0;
  while (x) { 
    rx = rx * 10 + x % 10; 
    x /= 10; 
  }
  while (y) { 
    ry = ry * 10 + y % 10; 
    y /= 10; 
  }
  x=rx;
  y=ry;
  char bufferx [buffer_size];
  char buffery [buffer_size];
  for(int8_t i=0;i<buffer_size;i++){
    uint8_t num = x%10;
    x /= 10;
    bufferx[i] = (('0'+num)&((!num)-1));
    num = y%10;
    y /= 10;
    buffery[i] = (('0'+num)&((!num)-1));
  }
  #if defined (ANSI)
    console_putstr("\x1b[");
    console_putstr(bufferx);
    console_putc(';');
    console_putstr(buffery);
    console_putc('H');
  #endif
}

void init_text_display(char* bg_color, char* color) {
#if defined (ANSI)
  console_putln(CLEAR_SCREEN);
  console_set_color(bg_color);
  console_set_color(color);
  console_putln(MOVE_CURSOR_POS(80,60));
#endif
}


