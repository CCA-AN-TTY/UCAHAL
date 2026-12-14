#include "c_drivers/ns15660a.h"
#include "hal_api.h"

inline void console_init(reg_t uart_addr) {
  UART_REG_ACC(uart_addr, UART_LCR) = 3;
  UART_REG_ACC(uart_addr, UART_FCR) = 1;
  UART_REG_ACC(uart_addr, UART_IER) = 1;
}