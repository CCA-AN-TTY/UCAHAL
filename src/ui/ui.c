/*
*
* THIS FILE CURRENTLY UNDER WIP STATE
* DEVELOPERS WORKING ON THIS FILE:
* <UCAHAL's main developer>
*
*/

#include "hal_api.h"
#include "ui/ui.h"
#include "ui/text_ui.h"
void (*init_display)(char* bg_color, char* color);



void set_display_mode(ui_mode mode) {
  if(mode == UI_TEXT){
    init_display = init_text_display;
  }else{
    console_putln("SORRY, OTHER UI MODE ARE UNAVALIABLE IN CURRENT MOMENT");
    init_display = init_text_display;
  }
}

void init_ui(char* bg_color, char* color){
  init_display(bg_color,color);
}