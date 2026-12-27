/*
*
* THIS FILE IS ON RELEASE STATE. CHANGES OCCUR RARELY.
* CONTRIBUTORS:
* <UCAHAL's main developer>
*
*/
#include "hal_api.h"
#if defined(__riscv)
  #if defined (SBI)
    #include "sbi/sbi.h"
    void hal_shutdown() {
      sbi_args_t sbi_args;
      sbi_args.EID = SBI_SHUTDOWN_EID;
      sbi_call(&sbi_args);
    }
  #endif
#endif