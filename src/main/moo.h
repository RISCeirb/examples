/*
 * File: moo.h
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-08-24 10:13:02 am
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 HerdWare
 * -----
 * Description: 
 */


#ifndef MOO_H 
#define MOO_H

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "board.h"
#include "hw.h"
#include "lib-herd.h"

#define SPLIT_MAX 4

#define FONT16_LENGTH 8
#define FONT16_HEIGTH 16

void main();

void moo_init(volatile uint16_t* frame_buffer, uint8_t nsplit);
void moo_text_line(uint8_t split);
void moo_text_ascii(uint8_t split, uint8_t *text, uint32_t size);
void moo_text_symbol(uint8_t split, uint8_t num, bool use_sep, uint16_t color_back, uint16_t color_symbol, bool over_back);
void moo_info_init(uint8_t split, uint16_t color_back, uint16_t color_font, bool over_back);
void moo_info_update(uint8_t split);

typedef struct {
  uint32_t lfull;
  uint32_t lsplit;
  uint32_t loffset;
  uint32_t hfull;
  uint32_t hsplit;
  uint32_t hoffset;
  volatile uint16_t *buffer;
  uint32_t wptr;
} s_FRAME;

extern s_FRAME FRAME_1080p;
extern s_FRAME FRAME_split[SPLIT_MAX];

extern const uint8_t FONT16_PLAIN[16];
extern const uint8_t FONT16_ASCII[256][16]; 
extern const uint8_t FONT16_SYMBOL[16][16]; 

void FONT16_separator (s_FRAME *frame, uint16_t color_back, bool over_back);
void FONT16_display (s_FRAME *frame, uint8_t *symbol, uint16_t color_back, uint16_t color_font, bool over_back);

#endif