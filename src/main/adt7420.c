/*
 * File: adt7420.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-08-22 11:34:53 am
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 HerdWare
 * -----
 * Description: 
 */


#include "adt7420.h"


void main() {  
  uart_config(UART_MAIN, UART_ON, UART_D8, UART_PARITY_YES, UART_STOP_ONE, UART_IRQ_RX_NO, UART_IRQ_TX_NO, UART_BAUD_230400);  
  uart_tx_array(UART_MAIN, "\nStart ADT7420 example ...\n", 27);
  __uart_tx_wait_idle(UART_MAIN); 

  
  adt7420_init(I2C0, 0x3);

  uint8_t adt_error;
  uint8_t adt_config[1];
  uint8_t adt_temp[2];
  uint8_t adt_id[1];
  uint32_t adt_dec[3];
    
  while(1) {
    dbg_uart_string(UART0, "ADT7420 ID:", false);
    adt7420_read_id(I2C0, 0x3, adt_id);
    dbg_uart_dump_hex(UART0, adt_id, 1, false);

    dbg_uart_string(UART0, "ADT7420 CONFIG:", false);
    adt7420_read_config(I2C0, 0x3, adt_config);
    dbg_uart_dump_hex(UART0, adt_config, 1, false);

    adt7420_write_config(I2C0, 0x3, 0, 1, 1, 0, 0, 1);
    while(!__i2c_idle(I2C0));

    dbg_uart_string(UART0, "ADT7420 CONFIG:", false);
    adt7420_read_config(I2C0, 0x3, adt_config);
    dbg_uart_dump_hex(UART0, adt_config, 1, false);

    wait_cycle(1000);

    adt_error = adt7420_read_temperature(I2C0, 0x3, adt_temp);
    if (adt_error) {
      dbg_uart_string(UART0, "ADT ERROR", false);
    } else {
      dbg_uart_string(UART0, "ADT TEMPERATURE:", false);
      
      dbg_uart_dump_hex(UART0, adt_temp, 2, false);
    }

    __adt7420_temperature_dec(adt_temp, adt_dec);

    uint8_t str_uart[20];
    sprintf(str_uart, "ADT DEC0: %d", adt_dec[0]);
    dbg_uart_string(UART0, str_uart, false);

    sprintf(str_uart, "ADT DEC1: %d", adt_dec[1]);
    dbg_uart_string(UART0, str_uart, false);

    sprintf(str_uart, "ADT DEC2: %d", adt_dec[2]);
    dbg_uart_string(UART0, str_uart, false);

    wait_cycle(CPU_FREQ);
  }
}
