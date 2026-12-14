#include <stdint.h>
#include "stm32f3xx_hal.h"

#ifndef UART_TR_H_
#define UART_TR_H_

void uart_init(void);
HAL_StatusTypeDef uart_send(const uint8_t* buf, uint16_t len);

#endif /* UART_TR_H_ */
