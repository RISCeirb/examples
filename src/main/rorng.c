/*
 * File: rorng.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2025-03-16 09:54:45 am
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2025 HerdWare
 * -----
 * Description: 
 */


#include "rorng.h"


void main() {  
  uart_config(UART_MAIN, UART_ON, UART_D8, UART_PARITY_YES, UART_STOP_ONE, UART_IRQ_RX_NO, UART_IRQ_TX_NO, UART_BAUD_230400);  
  uart_tx_array(UART_MAIN, "\nStart RO RNG example ...\n", 26);
  __uart_tx_wait_idle(UART_MAIN); 

  volatile uint8_t random;
  uint8_t rnd_str[20];
  
  s_RORNG *RORNG0= (s_RORNG *) 0x1c014000;
  RORNG0->CONFIG = 0x1;

  while (1) {
    if (RORNG0->STATUS & 0x1) {
      random = RORNG0->RANDOM;
      sprintf(rnd_str, "RANDOM: 0x%02x\n", random);
      uart_tx_array(UART_MAIN, rnd_str, 13);
    }
  }
}
