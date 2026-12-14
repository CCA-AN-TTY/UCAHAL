#ifndef UI_H
#define UI_H

typedef enum __attribute__ ((packed)) {
  UI_TEXT = 1,
  UI_PSEUDO_GRAPHICS = 2,
  UI_GRAPHICS = 3,
  UI_NONE = 4
}ui_mode;

extern void set_display_mode(ui_mode mode);

extern void init_ui(char* bg_color, char* color);


#endif  // UI_H