#include "spec.h"
#include "hal_api.h"
#include "memory/mem.h"

core_info_t* core_info;

//ARCH SPECIFIC FUNCTIONS START
struct gdt gdts[9];
static inline void make_gdt(unsigned char num,unsigned int base,unsigned char access_byte,unsigned int limit,unsigned char flags){
	gdts[num].limit=(unsigned short)(limit&0xffff);
	gdts[num].base_1=(unsigned short)(base &0xffff);
	gdts[num].base_2=(unsigned char)((base>>16)&0xff);
	gdts[num].accses_byte=access_byte;
	gdts[num].flags_and_limit=(unsigned char)(((limit>>16)&0x0f)|(flags&0xf0));
	gdts[num].base_3=(unsigned char)((base>>24)&0xff);
}
static inline void reg_all_gdt(){
	make_gdt(0,0,0,0,0);
	make_gdt(1,0,0x9A,0xfffff,0x40);//kernel mode code
	make_gdt(2,0,0x92,0xfffff,0x40);//kernel mode data
	make_gdt(3,0,0xBA,0xfffff,0xC);//ring 1 mode code
	make_gdt(4,0,0xB2,0xfffff,0xC);//ring 1 mode data
	make_gdt(5,0,0xDA,0xfffff,0xC);//ring 2 mode code
	make_gdt(6,0,0xD2,0xfffff,0xC);//ring 2 mode data
	make_gdt(7,0,0xFA,0xfffff,0xC);//ring 3 mode code
	make_gdt(8,0,0xF2,0xfffff,0xC);//ring 3 mode data
  //make_gdt(9,(unsigned int)TSS,0x89,(sizeof(*TSS)-1),0x0);
}
struct gdtr gdtsr;
void reg_gdtr(){
  gdtsr.limit=(unsigned short)(sizeof(gdts)-1);
  gdtsr.adress=(unsigned int)&gdts;
}
void init_gdt(){
  reg_all_gdt();
  reg_gdtr();
  asm volatile ("lgdt (%0)" : : "r"(&gdtsr));
  asm volatile (
    "ljmp $0x08, $flush_gdt \n"
    "flush_gdt: \n"
    "  mov $0x10, %%ax \n"
    "  mov %%ax, %%ds \n"
    "  mov %%ax, %%es \n"
    "  mov %%ax, %%fs \n"
    "  mov %%ax, %%gs \n"
    "  mov %%ax, %%ss \n"
    :
    :
    :  "ax" 
  );
}
//ARCH SPECIFIC FUNCTIONS END


//MANDATORY FUNCTIONS START

void init_spec() {
  core_info = (reg_t*)balloc(sizeof(reg_t));
  main_registers_t* main_registers = balloc(sizeof(main_registers_t));
  core_info->main_registers = main_registers;
  //init_gdt();
  //Currently leads to the error
}

__attribute__((always_inline)) inline uintn_t hal_get_core_id() {
  return core_info->core_id;
}

__attribute__((always_inline)) inline core_info_t* get_core_info_ptr() {
  return core_info;
}
__attribute__ ((always_inline)) inline void set_core_info_ptr(core_info_t* core_info_ptr){
  *core_info = *core_info_ptr;
}

__attribute__((always_inline)) inline reg_t swap_be(reg_t swap_num) {
  reg_t res;
  //WIP
  asm volatile ("mov eax,%0" :: "r"(swap_num));
  asm volatile ("bswap eax");
  asm volatile ("mov %0,eax" : "=r"(res));

  return res;
}

#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
__attribute__((always_inline)) inline reg_t mem_acc(reg_t addr) { return *((reg_t*)swap_be(addr)); }
#elif __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
__attribute__((always_inline)) inline reg_t mem_acc(reg_t addr) { return *((reg_t*)addr); }
#endif

__attribute__((always_inline)) inline void reg_snapshot() {
  core_info_t* core_info = get_core_info_ptr();
  //TODO
}
__attribute__((always_inline)) inline void reg_load() {
  core_info_t* core_info = get_core_info_ptr();
  //TODO
}

__attribute__((always_inline)) inline void reg_abi_snapshot(abi_arg_t* abi_arg) {
  core_info_t* core_info = get_core_info_ptr();
  //TODO
}

inline void halt(){
  asm volatile ("hlt");
}

//MANDATORY FUNCTIONS END

