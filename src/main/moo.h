/*
 * File: moo.h
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-08-28 04:44:14 pm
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
#define FONT16_HEIGHT 16

#define COLOR_BLACK   0x0000
#define COLOR_DRED    0x0006
#define COLOR_RED     0x000f
#define COLOR_DGREEN  0x0060
#define COLOR_GREEN   0x0272
#define COLOR_ORANGE  0x027d
#define COLOR_GREY    0x0333
#define COLOR_DBLUE   0x0600
#define COLOR_PINK    0x0808
#define COLOR_BLUE    0x0f30
#define COLOR_SKY     0x0fb8
#define COLOR_WHITE   0x0fff

#define COLOR_BACK    0x0310
#define COLOR_FONT    COLOR_WHITE
#define COLOR_LINE    COLOR_WHITE

#define MOO_LCUT      0
#define MOO_HCUT      8

void main();

void moo_init(volatile uint16_t* frame_buffer, uint8_t nsplit);
void moo_text_line(uint8_t split, bool use_init, bool use_prefix);
void moo_text_ascii(uint8_t split, uint8_t *text, uint32_t size, uint16_t color_font);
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