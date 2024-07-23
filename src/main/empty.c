/*
 * File: empty.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-07-23 04:15:26 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 HerdWare
 * -----
 * Description: 
 */


#include "empty.h"


void main() {  
  uart_config(UART_MAIN, 1, 1, 1, 1, 0, UART_BAUD_230400);  
  uart_tx_array(UART_MAIN, "\nStart empty example ...\n", 25);
  __uart_tx_wait_idle(UART_MAIN); 

  while (1) {
    
  }
}
