/*
 * File: advtimer.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-08-29 01:42:48 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 HerdWare
 * -----
 * Description: 
 */


#include "advtimer.h"

void irq_handler() {
  // Save registers
  asm volatile (
    "sw x2,   -4(sp)\n"
    "sw x1,   -8(sp)\n"
    "sw x3,   -12(sp)\n"
    "sw x4,   -16(sp)\n"
    "sw x5,   -20(sp)\n"
    "sw x6,   -24(sp)\n"
    "sw x7,   -28(sp)\n"
    "sw x8,   -32(sp)\n"
    "sw x9,   -36(sp)\n"
    "sw x10,  -40(sp)\n"
    "sw x11,  -44(sp)\n"
    "sw x12,  -48(sp)\n"
    "sw x13,  -52(sp)\n"
    "sw x14,  -56(sp)\n"
    "sw x15,  -60(sp)\n"
    "sw x16,  -64(sp)\n"
    "sw x17,  -68(sp)\n"
    "sw x18,  -72(sp)\n"
    "sw x19,  -76(sp)\n"
    "sw x20,  -80(sp)\n"
    "sw x21,  -84(sp)\n"
    "sw x22,  -88(sp)\n"
    "sw x23,  -92(sp)\n"
    "sw x24,  -96(sp)\n"
    "sw x25,  -100(sp)\n"
    "sw x26,  -104(sp)\n"
    "sw x27,  -108(sp)\n"
    "sw x28,  -112(sp)\n"
    "sw x29,  -116(sp)\n"
    "sw x30,  -120(sp)\n"
    "sw x31,  -124(sp)\n"
    "addi sp, sp, -128\n"
    : 
    : 
    : 
  );

  // Perform timer tasks
  volatile uint32_t claim = PLIC->CONTEXT[0].CLAIM_COMP;

  switch(claim) {
    case PLIC_PADVTIMER0:
      break;
    case PLIC_PADVTIMER1:
      advtimer_config(PADVTIMER1, ADVTIMER_OFF, 200);
      break;
    default:
  }

  PLIC->CONTEXT[0].CLAIM_COMP = claim;

  // Restore registers
  asm volatile (
    "li t0, (1 << 11)\n"
    "csrc mip, t0\n"
    "addi sp, sp, 128\n"
    "lw x1,   -8(sp)\n"
    "lw x3,   -12(sp)\n"
    "lw x4,   -16(sp)\n"
    "lw x5,   -20(sp)\n"
    "lw x6,   -24(sp)\n"
    "lw x7,   -28(sp)\n"
    "lw x8,   -32(sp)\n"
    "lw x9,   -36(sp)\n"
    "lw x10,  -40(sp)\n"
    "lw x11,  -44(sp)\n"
    "lw x12,  -48(sp)\n"
    "lw x13,  -52(sp)\n"
    "lw x14,  -56(sp)\n"
    "lw x15,  -60(sp)\n"
    "lw x16,  -64(sp)\n"
    "lw x17,  -68(sp)\n"
    "lw x18,  -72(sp)\n"
    "lw x19,  -76(sp)\n"
    "lw x20,  -80(sp)\n"
    "lw x21,  -84(sp)\n"
    "lw x22,  -88(sp)\n"
    "lw x23,  -92(sp)\n"
    "lw x24,  -96(sp)\n"
    "lw x25,  -100(sp)\n"
    "lw x26,  -104(sp)\n"
    "lw x27,  -108(sp)\n"
    "lw x28,  -112(sp)\n"
    "lw x29,  -116(sp)\n"
    "lw x30,  -120(sp)\n"
    "lw x31,  -124(sp)\n"
    "lw x2,   -4(sp)\n"
    "mret\n"
    : 
    : 
    : "t0"
  );
}

void main() {  
  uart_config(UART_MAIN, UART_ON, UART_D8, UART_PARITY_YES, UART_STOP_ONE, UART_IRQ_RX_NO, UART_IRQ_TX_NO, UART_BAUD_230400);  
  uart_tx_array(UART_MAIN, "\nStart advtimer example ...\n", 28);
  __uart_tx_wait_idle(UART_MAIN); 
  
  irq_init();

  PLIC->PRIORITY[PLIC_PADVTIMER0] = 0x00000001;
  PLIC->PRIORITY[PLIC_PADVTIMER1] = 0x00000002;
  PLIC->ENABLE[0] = 0x0000000f;

  advtimer_config(PADVTIMER0, ADVTIMER_ON, 1000);
  advtimer_config(PADVTIMER1, ADVTIMER_ON, 200);

  wait_cycle(500);

  volatile uint32_t claim = PLIC->CONTEXT[0].CLAIM_COMP;

  wait_cycle(20);

  PLIC->CONTEXT[0].CLAIM_COMP = claim;

  while (1) {
    
  }
}
