#ifndef HAL_API_H
#define HAL_API_H

#define HAL_VERSION "0.0.1"
#define HAL_CODENAME "WAITING INTER PROCESS"

// HAL_TYPES SECTION START 

typedef void (*void_func_ptr)(void);
#if defined(__riscv)
  #define STACK_SIZE 0x2000
  #if (__riscv_xlen == 64)
    #pragma message("RV64 ON")
    typedef unsigned char uint8_t;
    typedef unsigned short uint16_t;
    typedef unsigned int uint32_t;
    typedef unsigned long uint64_t;
    typedef uint64_t uintn_t;
    typedef uint64_t reg_t;
    typedef unsigned long long size_t;
    typedef signed char int8_t;
    typedef signed short int16_t;
    typedef signed int int32_t;
    typedef signed long int64_t;
    
    typedef uint64_t uptr_t;
    #ifdef DEBUG
      #define assert(exp) (if(!(exp)){console_putln("ASSERT FAILED");halt();})
    #else
      #define assert(exp) ((void)0)
    #endif
    #define tlsf_assert assert
    typedef uint64_t uintmax_t;
    typedef unsigned long long uintptr_t;
    typedef unsigned char bool;
    typedef long long ptrdiff_t;
    #define CHAR_BIT 8
    #define B_BIT ((1ULL << 63))
    #define INTERRUPT_BIT ((1ULL << 63))
    #define BIT_LEN 64
    #define PRIOR_BIT_LEN 63
    
    #define NULL ((void*)0)
    #define true ((bool)1)
    #define false ((bool)0)
    
    #define ANSI
  #elif (__riscv_xlen == 32)
    #pragma message("RV32 ON")
    typedef unsigned char uint8_t;
    typedef unsigned short uint16_t;
    typedef unsigned int uint32_t;
    typedef unsigned long long uint64_t;
    typedef uint32_t uintn_t;
    typedef uint32_t reg_t;
    typedef signed char int8_t;
    typedef signed short int16_t;
    typedef signed int int32_t;
    typedef signed long long int64_t;
    typedef reg_t size_t;
    
    typedef uint32_t uptr_t;
    #ifdef DEBUG
      #define assert(exp) (if(!(exp)){console_putln("ASSERT FAILED");halt();})
    #else
      #define assert(exp) ((void)0)
    #endif
    #define tlsf_assert assert
    typedef unsigned long long uintmax_t;
    typedef unsigned int uintptr_t;
    typedef unsigned char bool;
    typedef int ptrdiff_t;
    #define CHAR_BIT 4
    #define B_BIT ((1 << 31))
    #define INTERRUPT_BIT ((1 << 31))
    #define BIT_LEN 32
    #define PRIOR_BIT_LEN 31
    
    #define NULL ((void*)0)
    #define true ((bool)1)
    #define false ((bool)0)
    
    #define ANSI
  #endif
#elif defined (__i386__)
  #pragma message("I386 ON")
  typedef unsigned char uint8_t;
  typedef unsigned short uint16_t;
  typedef unsigned int uint32_t;
  typedef unsigned long long uint64_t;
  typedef uint32_t uintn_t;
  typedef uint32_t reg_t;
  typedef unsigned int size_t;
  typedef signed char int8_t;
  typedef signed short int16_t;
  typedef signed int int32_t;
  typedef signed long long int64_t;
  
  typedef uint32_t uptr_t;
  #ifdef DEBUG
    #define assert(exp) (if(!(exp)){console_putln("ASSERT FAILED");halt();})
  #else
    #define assert(exp) ((void)0)
  #endif
  #define tlsf_assert assert
  typedef uint64_t uintmax_t;
  typedef unsigned int uintptr_t;
  typedef unsigned char bool;
  typedef int ptrdiff_t;
  #define CHAR_BIT 4
  #define B_BIT ((1 << 31))
  #define BIT_LEN 32
  #define PRIOR_BIT_LEN 31
  
  #define NULL ((void*)0)
  #define true ((bool)1)
  #define false ((bool)0)
  #define VGA
#else
  #error "NOT SUPPORTED ARCH / NO ARCH"
#endif

extern __attribute__((always_inline)) inline reg_t mem_acc(reg_t addr);

#if defined(ANSI)
  #define BLACK "\x1b[90m"
  #define RED "\x1b[91m"
  #define GREEN "\x1b[92m"
  #define YELLOW "\x1b[93m"
  #define BLUE "\x1b[94m"
  #define MAGENTA "\x1b[95m"
  #define CYAN "\x1b[96m"
  #define WHITE "\x1b[97m"
  
  #define RESET "\x1b[0m"
  
  #define BG_RED "\x1b[101m"
  #define BG_GREEN "\x1b[102m"
  #define BG_YELLOW "\x1b[103m"
  #define BG_BLUE "\x1b[104m"
  #define BG_MAGENTA "\x1b[105m"
  #define BG_CYAN "\x1b[106m"
  #define BG_WHITE "\x1b[107m"
  
  #define RGB(r, g, b) ("\x1b[38;2;" #r ";" #g ";" #b "m")
  #define RGB_BG(r, g, b) ("\x1b[48;2;" #r ";" #g ";" #b "m")
  
  #define MOVE_CURSOR_UP(pos) ("\x1b[" #pos "A")
  #define MOVE_CURSOR_DOWN(pos) ("\x1b[" #pos "B")
  #define MOVE_CURSOR_RIGHT(pos) ("\x1b[" #pos "C")
  #define MOVE_CURSOR_LEFT(pos) ("\x1b[" #pos "D")
  #define MOVE_CURSOR_POS(x,y) ("\x1b[" #x ";" #y "H")
  
  #define CLEAR_SCREEN "\x1b[2J\x1b[H"

  typedef const char* color_t;
#elif defined(VGA)
  #define BLACK         ((0x00<<1)|1)
  #define BLUE          ((0x01<<1))
  #define GREEN         ((0x02<<1))
  #define CYAN          ((0x03<<1))
  #define RED           ((0x04<<1))
  #define MAGENTA       ((0x05<<1)) 
  #define BROWN         ((0x06<<1))
  #define LIGHT_GRAY    ((0x07<<1))
  #define DARK_GRAY     (((0x08<<1))|3)
  #define LIGHT_BLUE    ((0x09<<1))
  #define LIGHT_GREEN   ((0x0a<<1))
  #define LIGHT_CYAN    ((0x0b<<1))
  #define LIGHT_RED     ((0x0c<<1))
  #define LIGHT_MAGENTA ((0x0d<<1))
  #define LIGHT_YELLOW  ((0x0e<<1))
  #define WHITE         ((0x0f<<1))

  #define BLACK_VGA         0x00
  #define BLUE_VGA          0x01
  #define GREEN_VGA         0x02
  #define CYAN_VGA          0x03
  #define RED_VGA           0x04
  #define MAGENTA_VGA       0x05 
  #define BROWN_VGA         0x06
  #define LIGHT_GRAY_VGA    0x07
  #define DARK_GRAY_VGA     0x08
  #define LIGHT_BLUE_VGA    0x09
  #define LIGHT_GREEN_VGA   0x0a
  #define LIGHT_CYAN_VGA    0x0b
  #define LIGHT_RED_VGA     0x0c
  #define LIGHT_MAGENTA_VGA 0x0d
  #define LIGHT_YELLOW_VGA  0x0e
  #define WHITE_VGA         0x0f

  #define BG_BLACK         (0x00<<4)
  #define BG_BLUE          (0x01<<4)
  #define BG_GREEN         (0x02<<4)
  #define BG_CYAN          (0x03<<4)
  #define BG_RED           (0x04<<4)
  #define BG_MAGENTA       (0x05<<4)
  #define BG_BROWN         (0x06<<4)
  #define BG_LIGHT_GRAY    (0x07<<4)
  #define BG_DARK_GRAY     (0x08<<4)
  #define BG_LIGHT_BLUE    (0x09<<4)
  #define BG_LIGHT_GREEN   (0x0a<<4)
  #define BG_LIGHT_CYAN    (0x0b<<4)
  #define BG_LIGHT_RED     (0x0c<<4)
  #define BG_LIGHT_MAGENTA (0x0d<<4)
  #define BG_LIGHT_YELLOW  (0x0e<<4)
  #define BG_WHITE         (0x0f<<4)

  typedef uint8_t color_t;
  extern void vga_set_color(uint8_t color);
#endif


// HAL_TYPES SECTION END


typedef enum __attribute__((packed)) { memory_reserved = 0, memory_hole = 1, memory_avail = 2, memory_mmio = 3 } memory_type;

typedef struct __attribute__((aligned(BIT_LEN >> 2))) {
  uintn_t base_addr;
  uintn_t len;
  memory_type type;
  uint8_t m_info[(BIT_LEN >> 2) - 1];
} memory_info_t;

typedef struct __attribute__((aligned(BIT_LEN >> 2))) {
  uintn_t base_addr;
  uintn_t addr_len;
  uintn_t avail_mem;
  uintn_t memory_topology_len;
  memory_info_t** memory_map;
  uintn_t core_amounts;
  uintn_t main_core;
  reg_t main_core_paging_register_value;
} boot_info_t;


//HAL_SPEC SECTION START


#if defined(__riscv)
  typedef struct __attribute__((aligned(64))) {
    reg_t a0;
    reg_t a1;
    reg_t a2;
    reg_t a3;
    reg_t a4;
    reg_t a5;
    reg_t a6;
    reg_t a7;
    reg_t ra;
    reg_t sp;
  } main_registers_t;
  
  typedef struct __attribute__((aligned(64))) {
    reg_t a0;
    reg_t a1;
    reg_t a2;
    reg_t a3;
    reg_t a4;
    reg_t a5;
    reg_t a6;
    reg_t a7;
  } abi_arg_t;
#elif defined(__i386__)
  typedef struct __attribute__ ((aligned(64))) {
    reg_t eax;
    reg_t ebx;
    reg_t ecx;
    reg_t edx;
    reg_t eflags;
    reg_t cr0;
    reg_t cr2;
    reg_t cr3;
    reg_t cr4;
    reg_t cr8;
    reg_t rsp;
    reg_t rbp;
    reg_t rip;
  } main_registers_t;
  
  typedef struct __attribute__((aligned(64))) {
    reg_t arg0;
    reg_t arg1;
    reg_t arg2;
    reg_t arg3;
    reg_t arg4;
    reg_t arg5;
    reg_t arg6;
    reg_t arg7;
  } abi_arg_t;
#endif


typedef struct core_info_t core_info_t;


extern __attribute__((always_inline)) inline void reg_snapshot();
extern __attribute__((always_inline)) inline void reg_abi_snapshot(abi_arg_t* abi_arg);
extern __attribute__((always_inline)) inline uintn_t hal_get_core_id();
extern __attribute__((always_inline)) inline core_info_t* get_core_info_ptr();
extern __attribute__((always_inline)) inline void set_stack_top(reg_t new_stack_top,reg_t old_stack_top);
extern __attribute__((always_inline)) inline void set_core_info_ptr(core_info_t* core_info);

extern __attribute__((always_inline)) inline void halt();


extern void init_spec();


//HAL_SPEC SECTION END


typedef struct __attribute__((aligned(64))) core_info_t {
  uintn_t core_id;
  uintn_t stack_top;
  uintn_t dcache_block_size;
  uintn_t cpu_id;
  void* tlsf_base;
  main_registers_t* main_registers;
  uint8_t core_info[(64 - (((BIT_LEN >> 3) * 6) & 63))];
} core_info_t;


// HAL_PARSE SECTION START


#if defined(UEFI)
  typedef memory_info_t** tsmp_t;
#else
  #if defined(__riscv) && (__riscv_xlen == 64)
    #if defined(DTB)
      #pragma message("DTB RV64 ON")
      typedef void* tsmp_t;
    #else
      #pragma message("DTB RV64 OFF")
    #endif
  #elif defined(__riscv) && (__riscv_xlen == 32)
    #if defined(DTB)
      #pragma message("DTB RV32 ON")
      typedef void* tsmp_t;
    #else
      #pragma message("DTB RV32 OFF")
    #endif
  #elif defined(__i386__)
    typedef struct __attribute__ ((packed)){
      uint64_t base_addr;
      uint64_t length;
      uint32_t type;
    } memory_e820_type_t;

    typedef struct __attribute__ ((packed)){
      uint32_t type;
      uint32_t size;
    }mb2_tag;

    typedef struct __attribute__ ((packed)){
      uint32_t total_size;
      uint32_t reserved;
      mb2_tag* mb_2_tags;
    }mb2_info;

    typedef memory_e820_type_t* tsmp_t;
  #endif
#endif

extern void init_parse(tsmp_t tsmp);
extern void set_memory(boot_info_t* boot_info);



// HAL_PARSE SECTION END


extern uintn_t flags;

#if defined (__i386__)
  #define BIOS_BOOT (1<<0) //if 0, then UEFI boot
  //bit 1 reserved for the future
  #define I_486 (1<<2)
  #define I_586 (1<<3)
  #define I_686 ((1<<2)|(1<<3)) //ONLY I686 IS SUPPORTED RIGHT NOW
  #define CPU_FAMILY() (3+((flags&0b1100)>>2))
  //bit 4-31 reserved for the future use.
#endif

extern int hal_console_init(void);
extern __attribute__((noinline)) void hal_trap_init(reg_t core_id, uint8_t secondary_core);


// Topological-Semantic Mechanism Pointer (TSMP)

extern void hal_init(reg_t core_id, tsmp_t TSMP);

extern uint8_t __attribute__((always_inline)) highest_bit_index_64(uint64_t x);


// got from wikepedia, source: https://en.wikipedia.org/wiki/De_Bruijn_sequence
// under CC-BY-SA 4.0 SECTION START LINE
extern uint8_t __attribute__((always_inline)) highest_bit_index_32(uint32_t v);
// got from wikepedia, source: https://en.wikipedia.org/wiki/De_Bruijn_sequence
// under CC-BY-SA 4.0 END LINE

extern uint64_t be64(uint64_t input);
extern uint32_t be32(uint32_t input);



extern __attribute__((always_inline)) void console_putc(char c);
extern __attribute__((always_inline)) void console_putstr(const char* str);
extern __attribute__((always_inline)) void console_putln(const char* str);
extern __attribute__((always_inline)) void console_puthex(uintn_t hex);
extern __attribute__((always_inline)) void console_reset_color();
extern __attribute__((always_inline)) void console_putbin(unsigned char val);
extern __attribute__((always_inline)) void console_write(char* args[], int argc);
extern __attribute__((always_inline)) void console_set_color(color_t color);
extern __attribute__((always_inline)) char* console_input(char* str_ptr, uint16_t size);

// WIP
extern void hal_send_ipi(unsigned long core);
// WIP

extern void hal_shutdown();

// WIP
extern int hal_disk_initialize();
extern int hal_disk_status();
extern int hal_disk_read(uint8_t* buffer, uintn_t sector_id, uintn_t count);
extern int hal_disk_write(const uint8_t* buffer, uintn_t sector_id, uintn_t count);
// WIP

extern inline void memset(void* from, unsigned char val, uintn_t len);
extern inline void* memcpy(void* dest, const void* src, uintn_t n);
#endif  // HAL_API_H