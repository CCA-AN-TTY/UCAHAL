/*
*
* THIS FILE CURRENTLY UNDER WIP STATE
* DEVELOPERS WORKING ON THIS FILE:
* <UCAHAL's main developer>
*
*/
#include "spi.h"
#include "hal_api.h"


reg_t init_spi() {
  QSPI_REG(QSPI2_BASE_ADDR, SCKDIV) = 8;
  QSPI_REG(QSPI2_BASE_ADDR, SCKMODE) = 0;
  QSPI_REG(QSPI2_BASE_ADDR, FMT) = QSPI_FMT_PROTO_SINGLE | (8 << 16);
  QSPI_REG(QSPI2_BASE_ADDR, CSMODE) = 0;  // auto

  return 0;
}
