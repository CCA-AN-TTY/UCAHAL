#include "c_drivers/sdhci.h"
#include "hal_api.h"

#define REG_SD_COMMAND_GENGERATION_OFF 0
#define REG_SD_RESPONSE_OFF 0x10
#define REG_BUFF_DATA_PORT 0x20
#define REG_HOST_CONTROL_1_OFF 0x24
#define REG_INTERRUPT_CONTROLS_OFF 0x30
#define REG_CAPABILITIES_OFF 0x40

int init_sdhci(reg_t addr) {
  console_putln("SDHCI");
  console_puthex(*(uintn_t*)(addr+REG_CAPABILITIES_OFF));
  return 0;
}
