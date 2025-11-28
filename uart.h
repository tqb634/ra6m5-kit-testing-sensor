/*
 * uart.h
 *
 *  Created on: 26 thg 11, 2025
 *      Author: Admin
 */

#ifndef UART_H_
#define UART_H_

#include "hal_data.h"
#include "stdint.h"

void uart_init(void);
void uart_send_byte(uint8_t byte);
void uart_send_string(const char *str);
void uart_send_int(int num);
void uart_send_float(float value);

#endif /* UART_H_ */
