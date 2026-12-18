/*
*
* THIS FILE CURRENTLY UNDER WIP STATE
* DEVELOPERS WORKING ON THIS FILE:
* <UCAHAL's main developer>
*
*/
#include "sbi/uart.h"
#include "c_drivers/ns15660a.h"
#include "sbi/sbi.h"
#include "uart_spec.h"
#define CONSOLE_BUFF_LEN 128

char console_buff[CONSOLE_BUFF_LEN << 1];
char text_buff[CONSOLE_BUFF_LEN << 1];
char command_buff[CONSOLE_BUFF_LEN << 1];

extern __attribute__((always_inline)) int command(char* str, unsigned short curr_char);

int (*processing_func)(char* buff, uint16_t curr_pos);
int (*past_processing_func)(char* buff, uint16_t curr_pos);

reg_t uart_base = 0;

inline int hal_console_init() {
  console_putln("CONSOLE INIT");
  console_init(uart_base);
  processing_func = command;
  return 0;
}

inline sbi_ret_t console_getc() {
  sbi_args_t sbi_args = {0};
  sbi_args.EID = DBCN;
  sbi_args.FID = 1;
  sbi_args.a0 = CONSOLE_BUFF_LEN;
  sbi_args.a1 = (unsigned long)&console_buff;
  sbi_args.a2 = 0;
  sbi_ret_t ret = sbi_call(&sbi_args);
  return ret;
};

void console_putc(char c) {
  sbi_args_t sbi_args = {0};
  sbi_args.EID = DBCN;
  sbi_args.FID = 2;  // console wryte byte
  sbi_args.a0 = (unsigned char)c;

  sbi_call(&sbi_args);
}

void console_putstr(const char* str) {
  sbi_args_t sbi_args = {0};
  unsigned long len = 0;
  while (str[len] != '\0') len++;
  sbi_args.EID = DBCN;
  sbi_args.FID = 0;
  sbi_args.a0 = len;
  sbi_args.a1 = (unsigned long)str;
  sbi_call(&sbi_args);
}

void console_putln(const char* str) {
  if (!str) {
    return;
  }
  console_putstr(str);
  console_putc('\n');
}
uint32_t char_pos = 0;
uint32_t t_pos = 0;

__attribute__((retain)) inline void execute_command(char* buff, uint16_t char_p) {
  if (text_buff[t_pos] == '\n' || text_buff[t_pos] == '\r') {
    text_buff[t_pos] = '\0';
  }
  console_putstr(text_buff);
  if (processing_func(buff, char_p)) {
    console_putln("ERROR HAPPENED WHILE PROCESSING COMMAND");
  }
}

void console_isr() {
  sbi_ret_t ret = console_getc();
  if (ret.error) {
    console_putln("ERROR IN EXECUTING UART ISR!");
    return;
  }
  uintn_t i = 0;
  uintn_t t = 0;
  uintn_t c = char_pos;
  while (i < ret.value) {
    if (console_buff[i % CONSOLE_BUFF_LEN] == 0x7F || console_buff[i % CONSOLE_BUFF_LEN] == '\b') {
      text_buff[t] = '\b';
      t += 1;
      text_buff[t] = ' ';
      t += 1;
      text_buff[t] = '\b';
      if (c > 0) {
        c -= 1;
      }
      command_buff[c] = '\0';

      t += 1;
    } else if (console_buff[i % CONSOLE_BUFF_LEN] == '\n' || console_buff[i % CONSOLE_BUFF_LEN] == '\r') {
      text_buff[t] = '\r';
      t += 1;
      text_buff[t] = '\n';
      char_pos = c;
      t_pos = t;

      execute_command(&command_buff, char_pos);
      console_putc('\n');
      uint16_t base = 0;
      while (base < (t + 1)) {
        text_buff[base] = '\0';
        base++;
      }
      base = 0;
      while (base < (c + 1)) {
        command_buff[base] = '\0';
        base++;
      }
      t = 0;
      t_pos = 0;
      c = 0;
    } else {
      text_buff[t] = console_buff[i];
      command_buff[c] = console_buff[i];
      t += 1;
      c += 1;
    }
    console_buff[i] = '\0';
    i++;
  }

  char_pos = c;

  if (t) {
    console_putstr(text_buff);
  }
  i = 0;
  while (i < (t + 1)) {
    console_buff[i] = '\0';
    i++;
  }
}

char* gstr;
uint16_t gsize;

static int input_processing_func(char* buff, uint16_t curr_pos) {
  uint16_t i = 0;
  if (curr_pos > gsize) {
    return 2;  // small size error
  }
  for (uint16_t i = 0; i < curr_pos; i++) {
    gstr[i] = buff[i];
  }
  processing_func = past_processing_func;
  past_processing_func = 0;
  gstr = (char*)0;
  gsize = 0;
  // UAF protection

  return 0;
}

char* console_input(char* str_ptr, uint16_t size) {
  gstr = str_ptr;
  gsize = size;
  past_processing_func = processing_func;
  processing_func = input_processing_func;
  return str_ptr;
}

void console_puthex(uintn_t val) {  // for risc v 64
  const char* h = "0123456789ABCDEF";
  char s[17];
  for (int i = 0; i < 16; i++) {
    s[15 - i] = h[val & 0xF];
    val >>= 4;
  }
  s[16] = '\0';
  console_putstr("0x");
  console_putstr(s);
  console_putc('\n');
}

void console_putbin(unsigned char val) {
  for (int8_t i = 7; i >= 0; i--) {
    console_putc('0' + ((val >> i)&1));
  }
  console_putc('\n');
}

void console_write(char* args[], int argc) {
  console_putc('\n');

  if (argc < 2) {
    console_putln("ERROR: arguments are not enough than needed");
    return;
  }
  for (int i = 1; i < argc; i++) {
    console_putstr(args[i]);
    console_putc(' ');
  }
  console_putc('\n');
}
void console_clear_screen() { console_putstr("\x1B[2J\x1B[H"); }

void console_set_color(const char* color) { console_putstr(color); }

void console_reset_color() { console_putstr(RESET); }
