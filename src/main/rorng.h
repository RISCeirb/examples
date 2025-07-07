/*
 * File: rorng.h
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2025-03-16 09:52:53 am
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2025 HerdWare
 * -----
 * Description: 
 */


#ifndef EXAMPLE_RORNG_H 
#define EXAMPLE_RORNG_H

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "board.h"
#include "hw.h"
#include "lib-herd.h"

typedef struct {
  volatile uint32_t CONFIG;
  volatile uint32_t STATUS;
  volatile uint32_t RESERVED0[2];
  volatile uint8_t RANDOM;
} s_RORNG;

void main();



#endif