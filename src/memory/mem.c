/*
*
* THIS FILE IS ON RELEASE STATE. CHANGES OCCUR RARELY.
* CONTRIBUTORS:
* <UCAHAL's main developer>
*
*/
#include "memory/mem.h"

#include "hal_api.h"

uintn_t bptr;

void binit(uintn_t addr) { bptr = addr; }
void* balloc(size_t size) {
  void* ptr = (void*)bptr;
  bptr += size;
  return ptr;
}
void bfree(void* ptr, size_t size) {
  // dummy function
}
unsigned long malign(uintn_t size) {
  uintn_t res = bptr;
  res += (size - 1);
  res &= ~(size - 1);
  bptr = res;
  return res;
}
inline void memset(void* from, unsigned char val, uintn_t len) {
  for (uintn_t i = 0; i < len; i++) {
    ((unsigned char*)from)[i] = val;
  }
}
inline void* memcpy(void* dest, const void* src, uintn_t n) {
  unsigned char *d = dest;
  const unsigned char *s = src;
  while (n--){
    *d++ = *s++;
  }
  return dest;
}