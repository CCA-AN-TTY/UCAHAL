#ifndef NS15660A_H
#define NS15660A_H

#include "hal_api.h"
#define UART_REG_ACC(x, off) ((*(volatile unsigned int*)(x + off)))

#define UART_IER 1
#define UART_FCR 2
#define UART_LCR 3

extern inline void console_init(reg_t uart_addr);

#endif  // NS15660A_H