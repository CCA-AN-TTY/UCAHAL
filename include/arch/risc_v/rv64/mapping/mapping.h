#ifndef MAPPING_H
#define MAPPING_H
#include "hal_api.h"

typedef union{
  uint64_t raw;
  struct __attribute__ ((packed)){
    uint64_t ppn :44;
    uint16_t asid;
    uint8_t mode:4;
  }satp_struct;
}satp;

typedef union{
  uint64_t raw;
  struct __attribute__((packed)){
    uint8_t v:1;
    uint8_t r:1;
    uint8_t w:1;
    uint8_t x:1;
    uint8_t u:1;
    uint8_t g:1;
    uint8_t a:1;
    uint8_t d:1;
    uint8_t rsw:2;
    uint64_t ppn:44;
    uint8_t reserved:7;
    uint8_t pmbt:2;
    uint8_t n:1;
  }page_struct;
}sv_page_t;

extern int init_mapping(uint8_t multi_mapping_enabled,reg_t opaque,boot_info_t* boot_info);

#endif //MAPPING_H