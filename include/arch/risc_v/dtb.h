#ifndef DTB_H
#define DTB_H

//this was made for the future dtb-specific functions
#include "hal_api.h"

typedef struct core_list {
  uintn_t count;
  reg_t harts[];
};

extern struct core_list* core_list_dtb(void);

#endif
