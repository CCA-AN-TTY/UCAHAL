#include "mapping/sv39.h"
#include "mapping/mapping.h"

#define PAGING_FLAG_R 1
#define PAGING_FLAG_W (1<<1)
#define PAGING_FLAG_X (1<<2)
#define PAGING_FLAG_U (1<<3)
#define PAGING_FLAG_G (1<<4)


/*sv_page_t map_page(uint8_t flags,uintn_t paddr){
  sv_page_t res;
  res.ppn = paddr >> 12;
  res.v = 1;
  res.r = (flags&PAGING_FLAG_R);
  res.w = (flags&PAGING_FLAG_W)>>1;
  res.x = (flags&PAGING_FLAG_X)>>2
  res.u = (flags&PAGING_FLAG_U)>>3;
  res.g = (flags&PAGING_FLAG_G)>>4;

  return res;

}

uintn_t map_pages(uintn_t paddr,uintn_t pages,uintn_t vaddr,uint8_t flags){
  sv_page_t page;
  uint8_t level = (highest_bit_index_64(pages) / 9);
  uint8_t p_level = level;
  satp satp_val;
  asm volatile ("csrr satp,%0" : "=r"(satp_val.raw) :: "memory");
  uint64_t* level_page_addr = (uint64_t*)(satp_val.satp_struct.ppn << 12);
  uint16_t index = (vaddr >> 30) & 0x1ff; 
  while(level < 3){
    page = (sv_page_t)level_page_addr[index];
    if(page.ppn == 0 && level == 2){
      malign(0x1000);
      uint64_t addr = (uint64_t)balloc(0x1000);
      page.ppn = (addr>>12);
      page.v = 1;
    }
    level_page_addr = (uint64_t*)(page.ppn << 12);
    index = (vaddr >> (30 - (9*level))) & 0x1ff;
    level += 1;
  }
  level = 0;

  while(1){
    if(pages == 0){
      break;
    }
    if(pages < (1<< (12 + (p_level*9)))){
      page = (sv_page_t)level_page_addr[index + level];
      malign(0x1000);
      uint64_t addr = (uint64_t)balloc(0x1000);
      page.ppn = (addr>>12);
      page.v = 1;
      level_page_addr = (uint64_t*)addr;
      p_level -= 1;
    }
    page = (sv_page_t)level_page_addr[index + level];
    level += 1;

  }




  return 0;

}*/