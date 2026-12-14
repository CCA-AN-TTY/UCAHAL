#ifndef HAL_TYPES_H
#define HAL_TYPES_H

typedef void (*void_func_ptr)(void);
#if defined(__riscv)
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
#define assert(exp) ((void)0)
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
#define assert(exp) ((void)0)
#define tlsf_assert assert
typedef unsigned long long uintmax_t;
typedef unsigned int uintptr_t;
typedef unsigned char bool;
typedef int ptrdiff_t;
#define CHAR_BIT 4
#define B_BIT ((1ULL << 31))
#define INTERRUPT_BIT ((1ULL << 31))
#define BIT_LEN 32
#define PRIOR_BIT_LEN 31

#define NULL ((void*)0)
#define true ((bool)1)
#define false ((bool)0)

#define ANSI
#endif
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

#endif

#endif  // HAL_TYPES_H