/*
 * uart.c
 *
 *  Created on: 26 thg 11, 2025
 *      Author: Admin
 */

#include "uart.h"

void uart_init (void) {
    R_MSTP->MSTPCRB_b.MSTPB26 = 0;      // enable module SCI5

    R_SCI5->SCR = 0;                    // tắt Tx, Rx
    R_SCI5->SMR_b.CM = 0;               // chọn mode async
    R_SCI5->SCMR_b.CHR1 |= 1;           // CHR1 = 1, CHR = 0: 8 bit data
    R_SCI5->SMR_b.CHR = 0;
    R_SCI5->SMR_b.PE = 0;               // không dùng parity
    R_SCI5->SMR_b.STOP = 0;             // 1 stop bit
    R_SCI5->SMR_b.CKS = 0b01;           // n = 1
    R_SCI5->BRR_b.BRR = 80;             // N = 80
    R_SCI5->SCR_b.RE = 1;               // cho phép Rx
    R_SCI5->SCR_b.RIE = 1;              // Cho phép ngắt Rx
    R_SCI5->SCR_b.TE = 1;               // Cho phép Tx

    R_PMISC->PWPR_b.B0WI = 0;           // Enable writable PFS
    R_PMISC->PWPR_b.PFSWE = 1;
    R_PFS->PORT[5].PIN[01].PmnPFS_b.PMR=1;              // Peripheral mode phải cấu hình thành chế độ ngoại vi để nó chạy được mode ngoại vi, như trong trường hợp này là cho SCI
    R_PFS->PORT[5].PIN[01].PmnPFS_b.PSEL=0b00101;

    R_PFS->PORT[5].PIN[02].PmnPFS_b.PMR=1;
    R_PFS->PORT[5].PIN[02].PmnPFS_b.PSEL=0b00101;

    R_PMISC->PWPR_b.PFSWE = 0;          // Disable writable PFS
    R_PMISC->PWPR_b.B0WI = 1;

    uart_send_string("UART configured!\r\n");
}

void uart_send_byte(uint8_t byte) {
    // Wait until TDR empty
    while (R_SCI5->SSR_b.TDRE == 0);

    // Send a byte
    R_SCI5->TDR_b.TDR = byte;

    // Wait until finished sending
    while (R_SCI5->SSR_b.TEND == 0);
}

void uart_send_string(const char *str) {
    while (*str) {           // Loop until null terminator
        uart_send_byte(*str);
        str++;
    }
}

void uart_send_int(int num) {
    char buffer[10];
    int i = 0;

    // Negative number
    if (num < 0) {
        uart_send_byte('-');
        num = -num;
    }

    // Convert to ASCII
    do {
        buffer[i++] = (char)((num % 10) + '0');
        num /= 10;
    } while (num > 0);

    // Send in reverse
    while (i > 0) {
        uart_send_byte(buffer[--i]);
    }
}

void uart_send_float(float value) {
    int16_t intPart = (int16_t)value;           // integer part
    int16_t fracPart = (int16_t)((value - intPart) * 100);  // 2 decimal digits

    // Handle negative numbers
    if(value < 0) {
        intPart = -intPart;
        fracPart = -fracPart;
        uart_send_byte('-');   // send via UART
    }

    uart_send_int(intPart);
    uart_send_int('.');
    uart_send_int(fracPart);
}
