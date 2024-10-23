/*
 * File: meuh.h
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-09-17 04:39:46 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 HerdWare
 * -----
 * Description: 
 */


#ifndef EXAMPLE_MEUH_H 
#define EXAMPLE_MEUH_H

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "board.h"
#include "hw.h"
#include "lib-herd.h"

// Must be commented to disable
#define I2C0_ADT7420
#define I2C1_HDC1080
//#define I2C1_TCN75A

void main();

#endif