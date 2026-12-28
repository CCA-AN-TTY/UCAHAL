#ifndef DTB_H
#define DTB_H

//this was made for the future dtb-specific functions
#include "hal_api.h"

struct core_list {
  uintn_t count;
  reg_t harts[];
};

extern void* core_list_dtb(void);

#endif
