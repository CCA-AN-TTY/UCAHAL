/*
*
* THIS FILE CURRENTLY UNDER WIP STATE
* DEVELOPERS WORKING ON THIS FILE:
* <UCAHAL's main developer>
*
*/
#include "hal_api.h"
#include "memory/mem.h"
#include "ui/ui.h"
//#include "mapping/mapping.h"

#define STACK_SIZE 0x2000

extern char _end[];
extern char _stack_top[];

uintn_t flags = 0;


extern void kmain(reg_t core_id, boot_info_t* boot_info);


// got from wikepedia, source: https://en.wikipedia.org/wiki/De_Bruijn_sequence
// under CC-BY-SA 4.0 START LINE
static const uint8_t clz32_table[32] = {
    0, 1, 16, 2, 29, 17, 3, 22, 30, 20, 18, 11, 13, 4, 7, 23, 31, 15, 28, 21, 19, 10, 12, 6, 14, 27, 9, 5, 26, 8, 25, 24,
};

static uint32_t highest_bit_32(uint32_t n) {
  n |= (n >> 1);
  n |= (n >> 2);
  n |= (n >> 4);
  n |= (n >> 8);
  n |= (n >> 16);
  return n - (n >> 1);
}

uint8_t highest_bit_index_32(uint32_t v) {
  uint8_t position = clz32_table[(highest_bit_32(v) * 0x06EB14F9U) >> 27];
  return position;
}

// got from wikepedia, source: https://en.wikipedia.org/wiki/De_Bruijn_sequence
// under CC-BY-SA 4.0 END LINE

static const int clz64_table[64] = {
    63, 62, 61, 61, 60, 59, 59, 57, 59, 57, 56, 55, 54, 53, 52, 50, 53, 51, 49, 48, 47, 46, 45, 43, 44, 42, 41, 40, 39, 38, 37, 35,
    36, 34, 33, 32, 31, 30, 29, 27, 28, 26, 25, 24, 23, 22, 21, 19, 20, 18, 17, 16, 15, 14, 13, 11, 12, 10, 9,  8,  7,  6,  5,  3,
};

uint8_t highest_bit_index_64(uint64_t x) {
  x |= x >> 1;
  x |= x >> 2;
  x |= x >> 4;
  x |= x >> 8;
  x |= x >> 16;
  x |= x >> 32;
  return clz64_table[(x * 0x03F79D71B4CB0A89ULL) >> 58];
}


uint32_t be32(uint32_t input) {
#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
  return input;
#else
  uint32_t temp = 0;
  temp |= (input & 0xFF) << 24;
  temp |= (input & 0xFF00) << 8;
  temp |= (input & 0xFF0000) >> 8;
  temp |= (input & 0xFF000000) >> 24;
  return temp;
#endif
}

uint64_t be64(uint64_t input) {
#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
  return input;
#else
  uint64_t temp = 0;
  temp |= ((input >> 0) & 0xFF) << 56;
  temp |= ((input >> 8) & 0xFF) << 48;
  temp |= ((input >> 16) & 0xFF) << 40;
  temp |= ((input >> 24) & 0xFF) << 32;
  temp |= ((input >> 32) & 0xFF) << 24;
  temp |= ((input >> 40) & 0xFF) << 16;
  temp |= ((input >> 48) & 0xFF) << 8;
  temp |= ((input >> 56) & 0xFF) << 0;
  return temp;
#endif
}

// be32/be64 from smoldtb.c (MIT). Notice in docs/ folder

// TODO: in dtb.c in "check_compatibility" write a programm to find all
// extentions avaliable in each core

inline uint8_t branchless_equal_64(uint64_t num1, uint64_t num2) {
  uint8_t result = num1 ^ num2;
  result = (result << 1) >> highest_bit_index_64(result);
  return (((~result) << PRIOR_BIT_LEN) >> PRIOR_BIT_LEN);  // WIP
}


__attribute__ ((noinline)) static void hal_second_core_init(reg_t core_id,reg_t opaque){
  console_putln("SECOND INIT");

  halt();
}

void hal_init(reg_t core_id, tsmp_t tsmp) {
  
  console_puthex(core_id);
  console_putln("CORE ID:");
  if (!tsmp){
    hal_second_core_init(core_id,(uintn_t)tsmp);
  }

  console_putln("INIT");
  binit((uintn_t)_end);
  #if defined (__riscv)
    uintn_t new_stack_pointer = (uintn_t)balloc(STACK_SIZE) + STACK_SIZE;
    memcpy((void*)(new_stack_pointer-STACK_SIZE),(const void*)((uintn_t)_stack_top-STACK_SIZE),STACK_SIZE);
    console_putln("NEW_STACK POINTER");
    console_puthex(new_stack_pointer);
    console_putln("OLD STACK POINTER");
    console_puthex((uintn_t)_stack_top);
    set_stack_top(new_stack_pointer,(reg_t)_stack_top);
    memset((void*)((uintn_t)_stack_top-STACK_SIZE),0,STACK_SIZE);
  #endif


  core_info_t* core_info = balloc(sizeof(core_info_t));
  boot_info_t* boot_info = balloc(sizeof(boot_info_t));
  core_info->core_id = core_id;
  core_info->dcache_block_size = 64;
  set_core_info_ptr(core_info);
  init_parse(tsmp);

  hal_trap_init(core_id, 0);
  console_putln("BALLOC");
  console_putln("INIT SPEC");

  init_spec();

  //init_mapping(1,(reg_t)tsmp,boot_info);

  console_putln("SET MEMORY");


  #if defined (__riscv)
    set_memory(boot_info); //currently unavaliable in x86_32
  #endif


  console_putln("KMAIN");
  kmain(core_id, boot_info);

  halt();
}
