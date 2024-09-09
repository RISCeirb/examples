/*
 * File: scan7s.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-09-09 02:23:42 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 HerdWare
 * -----
 * Description: 
 */


#include "scan7s.h"


void main() {  
  uart_config(UART_MAIN, UART_ON, UART_D8, UART_PARITY_YES, UART_STOP_ONE, UART_IRQ_RX_NO, UART_IRQ_TX_NO, UART_BAUD_230400);  
  uart_tx_array(UART_MAIN, "\nStart Scan 7-segment example ...\n", 34);
  __uart_tx_wait_idle(UART_MAIN); 

#if (BOARD_SCAN7S_N > 0)
  scan7s_config(SCAN7S0, 0xff, SCAN7S_BSEG_0, SCAN7S_BALL_0, SCAN7S_MODE_CHAIN, 2000);
  __scan7s_write_c0_3_u32(SCAN7S0, 0x00000000);
  __scan7s_write_c4_7_u32(SCAN7S0, 0x00000000);
#endif

  uint8_t sec[2] = {0};
  uint8_t min[2] = {0};
  uint8_t hour[2] = {0};

  while (1) {
    wait_cycle(CPU_FREQ);

    if (sec[0] == 9) {
      sec[0] = 0;
      if (sec[1] == 5) {
        sec[1] = 0;
        if (min[0] == 9) {
          min[0] = 0;
          if (min[1] == 5) {
            min[1] = 0;
            if ((hour[1] == 2) && (hour[0] == 3)) {
              hour[0] = 0;
              hour[1] = 0;
            } else if (hour[0] == 9) {
              hour[0] = 0;
              hour[1] = hour[1] + 1;
            } else {
              hour[0] = hour[0] + 1;
            }
          } else {
            min[1] = min[1] + 1;
          }
        } else {
          min[0] = min[0] + 1;
        }
      } else {
        sec[1] = sec[1] + 1;
      }
    } else {
      sec[0] = sec[0] + 1;
    }

#if (BOARD_SCAN7S_N > 0)
    __scan7s_write_c0_3_u32(SCAN7S0, (uint32_t) ((min[1] << 24) | (min[0] << 16) | (sec[1] << 8) | (sec[0] << 0)));
    __scan7s_write_c4_7_u32(SCAN7S0, (uint32_t) ((0 << 24) | (0 << 16) | (hour[1] << 8) | (hour[0] << 0))); 
#endif   
  }
}
