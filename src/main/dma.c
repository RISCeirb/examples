/*
 * File: dma.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2025-08-22 07:19:01 am
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2025 HerdWare
 * -----
 * Description: 
 */


#include "dma.h"

uint32_t array0[16];
uint32_t array1[16];

void main() {  
  HAL_uart_config(HAL_UART_MAIN, HAL_UART_ON, HAL_UART_D8, HAL_UART_PARITY_YES, HAL_UART_STOP_ONE, HAL_UART_LOOP_NO, HAL_UART_IRQ_RX_NO, HAL_UART_IRQ_TX_NO, HAL_UART_BAUD_230400);  
  HAL_uart_tx_array(HAL_UART_MAIN, "\nStart DMA example ...\n", 23);
  __HAL_uart_tx_wait_idle(HAL_UART_MAIN);

  // Init: with DMA
  HAL_DMA0->WADDR[0] = (uint32_t) array0;
  HAL_DMA0->WADDR[1] = 0x00000000;
  HAL_DMA0->OFFSET[0] = 16*4;
  HAL_DMA0->OFFSET[1] = 0x00000000;
  HAL_DMA0->DATA[0] = 0xaa;
  HAL_dma_config(HAL_DMA0, HAL_DMA_ON, HAL_DMA_SIZE_B4, HAL_DMA_INTF_DATA, HAL_DMA_INTF_MILK);
  __HAL_dma_wait_idle(HAL_DMA0);

  // Init: without DMA
  for (uint32_t i = 0; i < 16; i++) {
    array1[i] = 0xbb;
  }

  // Copy: with DMA
  HAL_DMA0->RADDR[0] = (uint32_t) array1;
  HAL_DMA0->RADDR[1] = 0x00000000;
  HAL_dma_config(HAL_DMA0, HAL_DMA_ON, HAL_DMA_SIZE_B4, HAL_DMA_INTF_MILK, HAL_DMA_INTF_MILK);
  __HAL_dma_wait_idle(HAL_DMA0);

  while (1) {
    
  }
}
