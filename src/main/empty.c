/*
 * File: empty.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2025-07-09 02:53:47 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 - 2025 HerdWare
 * -----
 * Description: 
 */


#include "empty.h"


void main() {  
  HAL_uart_config(HAL_UART_MAIN, HAL_UART_ON, HAL_UART_D8, HAL_UART_PARITY_YES, HAL_UART_STOP_ONE, HAL_UART_LOOP_NO, HAL_UART_IRQ_RX_NO, HAL_UART_IRQ_TX_NO, HAL_UART_BAUD_230400);  
  HAL_uart_tx_array(HAL_UART_MAIN, "\nStart empty example ...\n", 25);
  __HAL_uart_tx_wait_idle(HAL_UART_MAIN); 

  while (1) {
    
  }
}
