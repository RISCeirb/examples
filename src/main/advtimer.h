/*
 * File: advtimer.h
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-08-29 11:23:12 am
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 HerdWare
 * -----
 * Description: 
 */


#ifndef ADVTIMER_H 
#define ADVTIMER_H

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "board.h"
#include "hw.h"
#include "lib-herd.h"

void main();
inline __attribute__ ((always_inline)) void irq_init() {
  asm volatile (
    "la t0, irq_handler\n"
    "csrw mtvec, t0\n"
    "li t0, (1 << 11)\n"
    "csrs mie, t0\n"
    "li t0, (1 << 3)\n"
    "csrs mstatus, t0\n"
    : 
    : 
    : "t0"
  );
}
__attribute__((naked)) void irq_handler();

#endif