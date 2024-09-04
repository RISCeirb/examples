/*
 * File: moo.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-09-04 11:32:57 am
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 HerdWare
 * -----
 * Description: 
 */


#include "moo.h"

uint32_t moo_lspace = 1;
uint32_t moo_hspace = 1;
uint8_t moo_prefix[SPLIT_MAX][100] = {0};
uint8_t moo_gpio_name[BOARD_GPIO_N][32][16] = {
#if (BOARD_GPIO_N > 0)
  {
    GPIOA_PIN0_NAME,
    GPIOA_PIN1_NAME,
    GPIOA_PIN2_NAME,
    GPIOA_PIN3_NAME,
    GPIOA_PIN4_NAME,
    GPIOA_PIN5_NAME,
    GPIOA_PIN6_NAME,
    GPIOA_PIN7_NAME,
    GPIOA_PIN8_NAME,
    GPIOA_PIN9_NAME,
    GPIOA_PIN10_NAME,
    GPIOA_PIN11_NAME,
    GPIOA_PIN12_NAME,
    GPIOA_PIN13_NAME,
    GPIOA_PIN14_NAME,
    GPIOA_PIN15_NAME,
    GPIOA_PIN16_NAME,
    GPIOA_PIN17_NAME,
    GPIOA_PIN18_NAME,
    GPIOA_PIN19_NAME,
    GPIOA_PIN20_NAME,
    GPIOA_PIN21_NAME,
    GPIOA_PIN22_NAME,
    GPIOA_PIN23_NAME,
    GPIOA_PIN24_NAME,
    GPIOA_PIN25_NAME,
    GPIOA_PIN26_NAME,
    GPIOA_PIN27_NAME,
    GPIOA_PIN28_NAME,
    GPIOA_PIN29_NAME,
    GPIOA_PIN30_NAME,
    GPIOA_PIN31_NAME
  },
#endif 
#if (BOARD_GPIO_N > 1)
  {
    GPIOB_PIN0_NAME,
    GPIOB_PIN1_NAME,
    GPIOB_PIN2_NAME,
    GPIOB_PIN3_NAME,
    GPIOB_PIN4_NAME,
    GPIOB_PIN5_NAME,
    GPIOB_PIN6_NAME,
    GPIOB_PIN7_NAME,
    GPIOB_PIN8_NAME,
    GPIOB_PIN9_NAME,
    GPIOB_PIN10_NAME,
    GPIOB_PIN11_NAME,
    GPIOB_PIN12_NAME,
    GPIOB_PIN13_NAME,
    GPIOB_PIN14_NAME,
    GPIOB_PIN15_NAME,
    GPIOB_PIN16_NAME,
    GPIOB_PIN17_NAME,
    GPIOB_PIN18_NAME,
    GPIOB_PIN19_NAME,
    GPIOB_PIN20_NAME,
    GPIOB_PIN21_NAME,
    GPIOB_PIN22_NAME,
    GPIOB_PIN23_NAME,
    GPIOB_PIN24_NAME,
    GPIOB_PIN25_NAME,
    GPIOB_PIN26_NAME,
    GPIOB_PIN27_NAME,
    GPIOB_PIN28_NAME,
    GPIOB_PIN29_NAME,
    GPIOB_PIN30_NAME,
    GPIOB_PIN31_NAME
  },
#endif 
#if (BOARD_GPIO_N > 2)
  {
    GPIOC_PIN0_NAME,
    GPIOC_PIN1_NAME,
    GPIOC_PIN2_NAME,
    GPIOC_PIN3_NAME,
    GPIOC_PIN4_NAME,
    GPIOC_PIN5_NAME,
    GPIOC_PIN6_NAME,
    GPIOC_PIN7_NAME,
    GPIOC_PIN8_NAME,
    GPIOC_PIN9_NAME,
    GPIOC_PIN10_NAME,
    GPIOC_PIN11_NAME,
    GPIOC_PIN12_NAME,
    GPIOC_PIN13_NAME,
    GPIOC_PIN14_NAME,
    GPIOC_PIN15_NAME,
    GPIOC_PIN16_NAME,
    GPIOC_PIN17_NAME,
    GPIOC_PIN18_NAME,
    GPIOC_PIN19_NAME,
    GPIOC_PIN20_NAME,
    GPIOC_PIN21_NAME,
    GPIOC_PIN22_NAME,
    GPIOC_PIN23_NAME,
    GPIOC_PIN24_NAME,
    GPIOC_PIN25_NAME,
    GPIOC_PIN26_NAME,
    GPIOC_PIN27_NAME,
    GPIOC_PIN28_NAME,
    GPIOC_PIN29_NAME,
    GPIOC_PIN30_NAME,
    GPIOC_PIN31_NAME
  },
#endif 
#if (BOARD_GPIO_N > 3)
  {
    GPIOD_PIN0_NAME,
    GPIOD_PIN1_NAME,
    GPIOD_PIN2_NAME,
    GPIOD_PIN3_NAME,
    GPIOD_PIN4_NAME,
    GPIOD_PIN5_NAME,
    GPIOD_PIN6_NAME,
    GPIOD_PIN7_NAME,
    GPIOD_PIN8_NAME,
    GPIOD_PIN9_NAME,
    GPIOD_PIN10_NAME,
    GPIOD_PIN11_NAME,
    GPIOD_PIN12_NAME,
    GPIOD_PIN13_NAME,
    GPIOD_PIN14_NAME,
    GPIOD_PIN15_NAME,
    GPIOD_PIN16_NAME,
    GPIOD_PIN17_NAME,
    GPIOD_PIN18_NAME,
    GPIOD_PIN19_NAME,
    GPIOD_PIN20_NAME,
    GPIOD_PIN21_NAME,
    GPIOD_PIN22_NAME,
    GPIOD_PIN23_NAME,
    GPIOD_PIN24_NAME,
    GPIOD_PIN25_NAME,
    GPIOD_PIN26_NAME,
    GPIOD_PIN27_NAME,
    GPIOD_PIN28_NAME,
    GPIOD_PIN29_NAME,
    GPIOD_PIN30_NAME,
    GPIOD_PIN31_NAME
  },
#endif 
};

void main() {  
  uart_config(UART_MAIN, UART_ON, UART_D8, UART_PARITY_YES, UART_STOP_ONE, UART_IRQ_RX_NO, UART_IRQ_TX_NO, UART_BAUD_230400);  
  uart_tx_array(UART_MAIN, "\nStart moonitor example ...\n", 28);
  __uart_tx_wait_idle(UART_MAIN); 

  dbg_uart_string(UART_MAIN, "VGA: Initialize...", false);

  volatile uint32_t* MIG_0 = (volatile uint32_t*) 0x80000000;

  DISPLAY0->ADDR = 0x80000000;
  DISPLAY0->OFFSET = 0x003f4800;
  DISPLAY0->CONFIG = 0x00000303;  // Resolution 3 (1080p), Aligned, Enabled

  moo_init((volatile uint16_t*) 0x80000000, 2);

  moo_text_line(0, true, true);
  moo_text_ascii(0, "a", 0, COLOR_FONT);
  moo_text_ascii(0, "b", 0, COLOR_FONT);
  moo_text_ascii(0, "c", 0, COLOR_FONT);
  moo_text_ascii(0, "d", 0, COLOR_FONT);

  moo_info_init(1, COLOR_BACK, COLOR_FONT, false);
  moo_info_update(1);

#if (BOARD_I2C_N >= 1)
  i2c_config(I2C0, I2C_ON, I2C_IRQ_OFF, I2C_IRQ_IDLE_OFF, I2C_IRQ_READ_NO, I2C_BAUD_100K, 0x00);

  uint8_t i2c0_scan[16];
  uint8_t i2c0_str[100];
  uint8_t i2c0_cnt = 0;

  i2c_scan_array(I2C0, i2c0_scan);

  for (uint32_t b = 0; b < 16; b = b + 1) {
    for (uint32_t b8 = 0; b8 < 8; b8 = b8 + 1) {
      if ((i2c0_scan[b] >> b8) & 0b1) {
        sprintf(i2c0_str, "I2C0 target 0x%02x", i2c0_cnt);
        moo_text_line(0, true, true);
        moo_text_ascii(0, i2c0_str, 0, COLOR_FONT);
      }
      i2c0_cnt = i2c0_cnt + 1;
    }
  }
#endif

#if (BOARD_I2C_N >= 2)
  i2c_config(I2C1, I2C_ON, I2C_IRQ_OFF, I2C_IRQ_IDLE_OFF, I2C_IRQ_READ_NO, I2C_BAUD_100K, 0x00);

  uint8_t i2c1_scan[16];
  uint8_t i2c1_str[100];
  uint8_t i2c1_cnt = 0;

  i2c_scan_array(I2C1, i2c1_scan);

  for (uint32_t b = 0; b < 16; b = b + 1) {
    for (uint32_t b8 = 0; b8 < 8; b8 = b8 + 1) {
      if ((i2c1_scan[b] >> b8) & 0b1) {
        sprintf(i2c1_str, "I2C1 target 0x%02x", i2c1_cnt);
        moo_text_line(0, true, true);
        moo_text_ascii(0, i2c1_str, 0, COLOR_FONT);
      }
      i2c1_cnt = i2c1_cnt + 1;
    }
  }
#endif

#if (BOARD_I2C_N >= 1)
  adt7420_init(I2C0, 0x3);
  uint8_t adt_temp[2];
  uint32_t adt_dec[3];
  uint8_t adt_error;
  uint8_t adt_str[16];
  uint16_t adt_color;
#endif

#if (BOARD_I2C_N >= 2)
  hdc1080_init(I2C1);
  uint32_t hdc_wait = (CPU_FREQ/1000000)* HDC1080_CONVTIME_14BIT_US;
  uint8_t hdc_meas[4];
  uint32_t hdc_dec_tmp[3];
  uint32_t hdc_dec_hum;
  uint8_t hdc_error;
  uint8_t hdc_str[16];
  uint16_t hdc_color;

  hdc1080_write_config(I2C1, HDC1080_HRES_14BIT, HDC1080_TRES_14BIT, HDC1080_MODE_BOTH, HDC1080_HEAT_OFF, HDC1080_RST_OFF);
  hdc_wait = hdc1080_calib_measure(I2C1, hdc_wait, 1000, hdc_meas);

  uint8_t tcn_temp[2];
  uint32_t tcn_dec[3];
  uint8_t tcn_error;
  uint8_t tcn_str[16];
  uint16_t tcn_color;
#endif


//  uint8_t dbg_str[100];
//  sprintf(dbg_str, "h: %d", hnum);
//  dbg_uart_string(UART_MAIN, dbg_str, false);

  while (1) {
#if (BOARD_BTN_N >= 2)
    if (gpio_pin_read_in(GPIO_BTN0, GPIO_PIN_BTN0)) {
      gpio_pin_inv(GPIO_LED0, GPIO_PIN_LED0);
    }
    if (gpio_pin_read_in(GPIO_BTN1, GPIO_PIN_BTN1)) {
      gpio_pin_inv(GPIO_LED1, GPIO_PIN_LED1);
    }  
#endif
#if (BOARD_SW_N >= 4)
    gpio_pin_write(GPIO_LED2, GPIO_PIN_LED2, gpio_pin_read_in(GPIO_SW2, GPIO_PIN_SW2));
    gpio_pin_write(GPIO_LED3, GPIO_PIN_LED3, gpio_pin_read_in(GPIO_SW3, GPIO_PIN_SW3)); 
#endif

    wait_cycle(CPU_FREQ * 1);
    moo_info_update(1);

#if (BOARD_I2C_N >= 1)
    moo_text_line(0, true, true);
    moo_text_ascii(0, "Temperature (ADT7420): ", 0, COLOR_FONT);
    adt_error = adt7420_read_temperature(I2C0, 0x3, adt_temp);
    if (!adt_error) {
      __adt7420_temperature_dec(adt_temp, adt_dec);
      if (adt_dec[0]) {
        sprintf(adt_str, "-%d.%d", adt_dec[1], (adt_dec[2] / 10000));
      } else {
        sprintf(adt_str, "+%d.%d", adt_dec[1], (adt_dec[2] / 10000));
      }      

      if (adt_dec[1] > 30) {
        adt_color = COLOR_RED;
      } else if (adt_dec[1] > 20) {
        adt_color = COLOR_ORANGE;
      } else if (adt_dec[1] > 10) {
        adt_color = COLOR_GREEN;
      } else if (adt_dec[1] > 0) {
        adt_color = COLOR_SKY;
      } else {
        adt_color = COLOR_BLUE;
      }

      moo_text_ascii(0, adt_str, 0, adt_color);
      moo_text_ascii(0, "C", 0, COLOR_FONT);
    }   
#endif 

#if (BOARD_I2C_N >= 2)
    hdc_error = hdc1080_read_measure(I2C1, hdc_meas, hdc_wait);
    if (!hdc_error) {
      moo_text_line(0, true, true);
      moo_text_ascii(0, "Temperature (HDC1080): ", 0, COLOR_FONT);
      __hdc1080_temperature_dec(hdc_meas, hdc_dec_tmp);

      if (hdc_dec_tmp[0]) {
        sprintf(hdc_str, "-%d.0", hdc_dec_tmp[1]);
      } else {
        sprintf(hdc_str, "+%d.0", hdc_dec_tmp[1]);
      }      

      if (hdc_dec_tmp[1] > 30) {
        hdc_color = COLOR_RED;
      } else if (hdc_dec_tmp[1] > 20) {
        hdc_color = COLOR_ORANGE;
      } else if (hdc_dec_tmp[1] > 10) {
        hdc_color = COLOR_GREEN;
      } else if (hdc_dec_tmp[1] > 0) {
        hdc_color = COLOR_SKY;
      } else {
        hdc_color = COLOR_BLUE;
      }

      moo_text_ascii(0, hdc_str, 0, hdc_color);
      moo_text_ascii(0, "C", 0, COLOR_FONT);

      moo_text_line(0, true, true);
      moo_text_ascii(0, "Humidity (HDC1080): ", 0, COLOR_FONT);
      __hdc1080_humidity_dec(hdc_meas, &hdc_dec_hum);
      sprintf(hdc_str, "%d%%", hdc_dec_hum);
      moo_text_ascii(0, hdc_str, 0, COLOR_SKY);      
    } else {
      hdc_wait = hdc1080_calib_measure(I2C1, hdc_wait, 1000, hdc_meas);
//      sprintf(dbg_str, "NEW CALIB, cycle: %d", wait);
//      dbg_uart_string(UART_MAIN, dbg_str, false);
    }  

    tcn_error = tcn75a_read_temperature(I2C1, 0b111, tcn_temp);
    if (!tcn_error) {
      moo_text_line(0, true, true);
      moo_text_ascii(0, "Temperature (TCN75A): ", 0, COLOR_FONT);
      __tcn75a_temperature_dec(tcn_temp, tcn_dec);

      if (tcn_dec[0]) {
        sprintf(tcn_str, "-%d.0", tcn_dec[1]);
      } else {
        sprintf(tcn_str, "+%d.0", tcn_dec[1]);
      }      

      if (tcn_dec[1] > 30) {
        tcn_color = COLOR_RED;
      } else if (tcn_dec[1] > 20) {
        tcn_color = COLOR_ORANGE;
      } else if (tcn_dec[1] > 10) {
        tcn_color = COLOR_GREEN;
      } else if (tcn_dec[1] > 0) {
        tcn_color = COLOR_SKY;
      } else {
        tcn_color = COLOR_BLUE;
      }

      moo_text_ascii(0, tcn_str, 0, tcn_color);
      moo_text_ascii(0, "C", 0, COLOR_FONT);    
    } else {
      moo_text_line(0, true, true);
      moo_text_ascii(0, "No response (TCN75A).", 0, COLOR_FONT);
    } 
#endif 
  }
}

void moo_init(volatile uint16_t* frame_buffer, uint8_t nsplit) {
  for (uint32_t px = 0; px < 1920 * 1080; px = px + 1) {
    frame_buffer[px] = COLOR_BACK;
  }

  uint32_t lsplit = (1920 - ((nsplit - 1) * 2)) / nsplit;

  for (uint32_t s = 0; s < nsplit; s = s + 1) {
    FRAME_split[s].lfull = 1920;
    FRAME_split[s].lsplit = lsplit;
    FRAME_split[s].loffset = s * (lsplit + 2);
    FRAME_split[s].hfull = 1080;
    FRAME_split[s].hsplit = 1080;
    FRAME_split[s].hoffset = 0;
    FRAME_split[s].buffer = (volatile uint16_t *) frame_buffer;
    FRAME_split[s].wptr = (1920 * moo_hspace) + s * (lsplit + 2) + moo_lspace;
    
    strcpy(moo_prefix[s],">:");
  }

  if (nsplit > 1) {
    for (uint32_t l = 0; l < 1080; l = l + 1) {
      uint32_t px = 0;

      for (uint32_t s = 0; s < (nsplit - 1); s = s + 1) {
        px = px + lsplit;

        frame_buffer[l * 1920 + px + 0] = COLOR_LINE;
        frame_buffer[l * 1920 + px + 1] = COLOR_LINE;
        px = px + 2;
      }
    }
  }
}

void moo_text_ascii(uint8_t split, uint8_t *text, uint32_t size, uint16_t color_font) {
  uint32_t c = 0;

  while ((c < size) || ((size == 0) && (text[c] != '\0'))) {
    FONT16_display (&FRAME_split[split], (uint8_t *) FONT16_ASCII[text[c]], COLOR_BACK, color_font, true);
    FONT16_separator (&FRAME_split[split], COLOR_BACK, false);
    c = c + 1;

    if ((split == 0) && (((FRAME_split[split].wptr % FRAME_split[split].lfull) + (FONT16_LENGTH + 1)) > FRAME_split[split].lsplit)) {
      moo_text_line(split, false, false);
    }
    
    if ((split != 0) && (((FRAME_split[split].wptr % FRAME_split[split].lfull) + (FONT16_LENGTH + 1)) > (((split + 1) * FRAME_split[split].lsplit) + (split * 2)))) {
      moo_text_line(split, false, false);
    }
  }  
}

void moo_text_line(uint8_t split, bool use_init, bool use_prefix) {  
  uint32_t hnum = (FRAME_split[split].wptr / FRAME_split[split].lfull);
  uint32_t hinit;
    
  if ((hnum + (FONT16_HEIGHT + 1) + MOO_HCUT) >= FRAME_split[split].hfull) {
    FRAME_split[split].wptr = (FRAME_split[split].hoffset + moo_hspace) * FRAME_split[split].lfull + FRAME_split[split].loffset + moo_lspace;
    hinit = (FONT16_HEIGHT + 1) * 2;
  } else if ((hnum + ((FONT16_HEIGHT + 1) * 2)) > FRAME_split[split].hfull) {
    FRAME_split[split].wptr = (hnum + (FONT16_HEIGHT + 1)) * FRAME_split[split].lfull + FRAME_split[split].loffset + moo_lspace;
    hinit = (FONT16_HEIGHT + 1) * 1;
  } else {
    FRAME_split[split].wptr = (hnum + (FONT16_HEIGHT + 1)) * FRAME_split[split].lfull + FRAME_split[split].loffset + moo_lspace;
    hinit = (FONT16_HEIGHT + 1) * 2;
  }
  hnum = (FRAME_split[split].wptr / FRAME_split[split].lfull);

  if (use_init) {
    for (uint32_t h = 0; h < hinit; h = h + 1) {
      uint32_t wptr = ((hnum + h) * FRAME_split[split].lfull) + FRAME_split[split].loffset;

      for (uint32_t l = 0; l < FRAME_split[split].lsplit; l = l + 1) {
        FRAME_split[split].buffer[wptr + l] = COLOR_BACK;
        DISPLAY_LATENCY
      }
    } 
  } 

  if (use_prefix) {
    moo_text_ascii(split, moo_prefix[split], 0, COLOR_FONT);
  }
}

void moo_text_symbol(uint8_t split, uint8_t num, bool use_sep, uint16_t color_back, uint16_t color_symbol, bool over_back) {
  FONT16_display (&FRAME_split[split], (uint8_t *) FONT16_SYMBOL[num], color_back, color_symbol, over_back);
  if (use_sep) {
    FONT16_separator (&FRAME_split[split], COLOR_BACK, false);
  }  

  if (((FRAME_split[split].wptr % FRAME_split[split].lfull) + 9) > ((split + 1) * (FRAME_split[split].lsplit + 2))) {
    FRAME_split[split].wptr = ((FRAME_split[split].wptr / FRAME_split[split].lfull) + 16 + moo_hspace) * FRAME_split[split].lfull + FRAME_split[split].loffset + moo_lspace;
  }    
}


void moo_info_init(uint8_t split, uint16_t color_back, uint16_t color_font, bool over_back) {
  strcpy(moo_prefix[split], "");

  // Line 0: LOGO  
  for (uint32_t h = 0; h < 136; h = h + 1) {
    FRAME_split[split].wptr = ((FRAME_split[split].hoffset + h) * FRAME_split[split].lfull) + FRAME_split[split].loffset + ((FONT16_LENGTH + 1) * (1 + 0));

    for (uint32_t l = 0; l < 288; l = l + 1) {
      FRAME_split[split].buffer[FRAME_split[split].wptr + l] = COLOR_WHITE;
    }
  }

  // Line 0: INFO
  FRAME_split[split].wptr = ((FRAME_split[split].hoffset + ((FONT16_HEIGHT + 1) * 0)) * FRAME_split[split].lfull) + FRAME_split[split].loffset + ((FONT16_LENGTH + 1) * (1 + 1) + 288);
  moo_text_ascii(split, "BOARD: ", 0, COLOR_FONT);
  moo_text_ascii(split, BOARD_NAME, 16, COLOR_FONT);

  FRAME_split[split].wptr = ((FRAME_split[split].hoffset + ((FONT16_HEIGHT + 1) * 1)) * FRAME_split[split].lfull) + FRAME_split[split].loffset + ((FONT16_LENGTH + 1) * (1 + 1) + 288);
  moo_text_ascii(split, "HW: ", 0, COLOR_FONT);
  moo_text_ascii(split, HW_NAME, 16, COLOR_FONT);

  FRAME_split[split].wptr = ((FRAME_split[split].hoffset + ((FONT16_HEIGHT + 1) * 2)) * FRAME_split[split].lfull) + FRAME_split[split].loffset + ((FONT16_LENGTH + 1) * (1 + 1) + 288);
  moo_text_ascii(split, "DATE: ", 0, COLOR_FONT);
  moo_text_ascii(split, __DATE__, 11, COLOR_FONT);
  moo_text_ascii(split, " ", 0, COLOR_FONT);
  moo_text_ascii(split, __TIME__, 8, COLOR_FONT);

  // Line 10
  for (uint32_t g = 0; g < BOARD_GPIO_N; g = g + 1) {
    for (uint32_t p = 0; p < 32; p = p + 1) {
      FRAME_split[split].wptr = ((FRAME_split[split].hoffset + ((FONT16_HEIGHT + 1) * (p + 10))) * FRAME_split[split].lfull) + FRAME_split[split].loffset + ((FONT16_LENGTH + 1) * (1 + (27 * g)));

      moo_text_ascii(split, "[", 0, COLOR_FONT);
      moo_text_symbol(split, 1, false, COLOR_BACK, COLOR_GREY, false);
      moo_text_symbol(split, 2, true, COLOR_BACK, COLOR_GREY, false);
      moo_text_ascii(split, "] ", 0, COLOR_FONT);
      uint8_t pin_mode[5];
      switch (gpio_pin_read_mode((s_GPIO *) GPIO_LIST[g], p)) {
        case GPIO_IN:
          strcpy(pin_mode, "IN  ");
          break;
        case GPIO_OUT:
          strcpy(pin_mode, "OUT ");
          break;
        default:
          strcpy(pin_mode, "XXX ");
      }
      moo_text_ascii(split, pin_mode, 4, COLOR_FONT);
      moo_text_ascii(split, (uint8_t *) GPIO_PIN_NAME[g][p], 16, COLOR_FONT);
    }
  }
}

void moo_info_update(uint8_t split) {
  // Line 10
  for (uint32_t g = 0; g < BOARD_GPIO_N; g = g + 1) {
    for (uint32_t p = 0; p < 32; p = p + 1) {
      FRAME_split[split].wptr = ((FRAME_split[split].hoffset + ((FONT16_HEIGHT + 1) * (p + 10))) * FRAME_split[split].lfull) + FRAME_split[split].loffset + ((FONT16_LENGTH + 1) * (1 + (27 * g)));

      // COLOR
      FRAME_split[split].wptr = FRAME_split[split].wptr + (FONT16_LENGTH + 1) * 1;
      if (gpio_pin_read((s_GPIO *) GPIO_LIST[g], p)) {
        moo_text_symbol(split, 1, false, COLOR_BACK, COLOR_DGREEN, false);
        moo_text_symbol(split, 2, true, COLOR_BACK, COLOR_DGREEN, false);
      } else {
        moo_text_symbol(split, 1, false, COLOR_BACK, COLOR_GREY, false);
        moo_text_symbol(split, 2, true, COLOR_BACK, COLOR_GREY, false);
      }

      // MODE
      FRAME_split[split].wptr = FRAME_split[split].wptr + (FONT16_LENGTH + 1) * 2;
      uint8_t pin_mode[5];
      switch (gpio_pin_read_mode((s_GPIO *) GPIO_LIST[g], p)) {
        case GPIO_IN:
          strcpy(pin_mode, "IN  ");
          break;
        case GPIO_OUT:
          strcpy(pin_mode, "OUT ");
          break;
        default:
          strcpy(pin_mode, "XXX ");
      }
      moo_text_ascii(split, pin_mode, 4, COLOR_FONT);
    }
  }
}

s_FRAME FRAME_1080p = {
  .lfull = 1920,
  .lsplit = 1920,
  .loffset = 0,
  .hfull = 1080,
  .hsplit = 1080,
  .hoffset = 0,
  .buffer = (volatile uint16_t *) 0x00000000,
  .wptr = 0
};

s_FRAME FRAME_split[SPLIT_MAX];

const uint8_t FONT16_PLAIN[16] = {
  0b11111111,
  0b11111111,
  0b11111111,
  0b11111111,
  0b11111111,
  0b11111111,
  0b11111111,
  0b11111111,
  0b11111111,
  0b11111111,
  0b11111111,
  0b11111111,
  0b11111111,
  0b11111111,
  0b11111111,
  0b11111111  
};

const uint8_t FONT16_ASCII[256][16] = {  
  { // 0: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  },  
  { // 1: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 2: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 3: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 4: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  },
  { // 5: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 6: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 7: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 8: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 9: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  },
  { // 10: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 11: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 12: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 13: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 14: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  },
  { // 15: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 16: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 17: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 18: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 19: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  },
  { // 20: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 21: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 22: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 23: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 24: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  },
  { // 25: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 26: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 27: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 28: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 29: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  },
  { // 30: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 31: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 32: SPACE
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 33: !
    0b00000000,
    0b00000000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00000000,
    0b00011000,
    0b00011000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 34: ""
    0b00000000,
    0b01101100,
    0b01101100,
    0b01101100,
    0b01101100,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  },
  { // 35: #
    0b00000000,
    0b00000000,
    0b00010010,
    0b00010010,
    0b00110110,
    0b01111111,
    0b00100100,
    0b00100100,
    0b11111110,
    0b01101100,
    0b01001000,
    0b01001000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 36: $
    0b00000000,
    0b00010000,
    0b00111100,
    0b01010100,
    0b1010000,
    0b01010000,
    0b01010000,
    0b00111000,
    0b00010100,
    0b00010010,
    0b10010100,
    0b01111000,
    0b00010000,
    0b00010000,
    0b00000000,
    0b00000000
  }, 
  { // 37: %
    0b00000000,
    0b00000000,
    0b11110000,
    0b10010000,
    0b10010000,
    0b11110011,
    0b00001100,
    0b00110000,
    0b11001111,
    0b00001001,
    0b00001001,
    0b00001111,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 38: &
    0b00000000,
    0b00000000,
    0b00111100,
    0b11000110,
    0b11000110,
    0b01101100,
    0b00110000,
    0b01011001,
    0b11001101,
    0b11000110,
    0b01100011,
    0b00111111,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 39: '
    0b00000000,
    0b00000000,
    0b00010000,
    0b00010000,
    0b00010000,
    0b00010000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  },
  { // 40: (
    0b00000000,
    0b00000100,
    0b00001100,
    0b00011000,
    0b00011000,
    0b00010000,
    0b00110000,
    0b00110000,
    0b00110000,
    0b00010000,
    0b00011000,
    0b00011000,
    0b00001100,
    0b00000100,
    0b00000000,
    0b00000000
  }, 
  { // 41: )
    0b00000000,
    0b00100000,
    0b00110000,
    0b00011000,
    0b00011000,
    0b00001000,
    0b00001100,
    0b00001100,
    0b00001100,
    0b00001000,
    0b00011000,
    0b00011000,
    0b00110000,
    0b00100000,
    0b00000000,
    0b00000000
  }, 
  { // 42: *
    0b00000000,
    0b00000000,
    0b00000000,
    0b00010000,
    0b10010010,
    0b01111100,
    0b00111000,
    0b01111100,
    0b10010010,
    0b00010000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 43: +
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00010000,
    0b00010000,
    0b00010000,
    0b11111110,
    0b00010000,
    0b00010000,
    0b00010000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 44: ,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00011000,
    0b00011000,
    0b00010000,
    0b00110000,
    0b00000000,
    0b00000000
  },
  { // 45: -
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00111000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 46: .
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00011000,
    0b00011000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 47: /
    0b00000000,
    0b00000000,
    0b00000010,
    0b00000110,
    0b00000100,
    0b00001100,
    0b00001000,
    0b00011000,
    0b00010000,
    0b00110000,
    0b00100000,
    0b01100000,
    0b01000000,
    0b11000000,
    0b00000000,
    0b00000000
  }, 
  { // 48: 0
    0b00000000,
    0b00000000,
    0b00111000,
    0b01101100,
    0b11000110,
    0b11000110,
    0b11010110,
    0b11010110,
    0b11000110,
    0b11000110,
    0b01101100,
    0b00111000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 49: 1
    0b00000000,
    0b00000000,
    0b01111000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b01111110,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  },
  { // 50: 2
    0b00000000,
    0b00000000,
    0b00111000,
    0b01000110,
    0b00000010,
    0b00000010,
    0b00000110,
    0b00001100,
    0b00011000,
    0b00110000,
    0b01100000,
    0b01111110,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 51: 3
    0b00000000,
    0b00000000,
    0b01111000,
    0b00000110,
    0b00000110,
    0b00000110,
    0b00111000,
    0b00000100,
    0b00000110,
    0b00000110,
    0b00000100,
    0b01111000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 52: 4
    0b00000000,
    0b00000000,
    0b00001100,
    0b00011100,
    0b00101100,
    0b01001100,
    0b01001100,
    0b10001100,
    0b11111110,
    0b00001100,
    0b00001100,
    0b00001100,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 53: 5
    0b00000000,
    0b00000000,
    0b00111110,
    0b00100000,
    0b00100000,
    0b00111100,
    0b00000110,
    0b00000010,
    0b00000010,
    0b00000010,
    0b00000110,
    0b01111000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 54: 6
    0b00000000,
    0b00000000,
    0b00011100,
    0b00100000,
    0b01000000,
    0b01011000,
    0b01100110,
    0b01000010,
    0b01000010,
    0b01000010,
    0b01100110,
    0b00111100,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  },
  { // 55: 7
    0b00000000,
    0b00000000,
    0b01111110,
    0b00000010,
    0b00000010,
    0b00000100,
    0b00000100,
    0b00001100,
    0b00001000,
    0b00001000,
    0b00010000,
    0b00110000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 56: 8
    0b00000000,
    0b00000000,
    0b00111100,
    0b01100110,
    0b01000010,
    0b01100110,
    0b00111100,
    0b01100110,
    0b01000010,
    0b01000010,
    0b01100110,
    0b00111100,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 57: 9
    0b00000000,
    0b00000000,
    0b00111100,
    0b01100110,
    0b01000010,
    0b01000010,
    0b01100110,
    0b00111010,
    0b00000010,
    0b00000010,
    0b00000110,
    0b00111100,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 58: :
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00011000,
    0b00011000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00011000,
    0b00011000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 59: ;
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00011000,
    0b00011000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00011000,
    0b00011000,
    0b00010000,
    0b00100000,
    0b00000000,
    0b00000000
  },
  { // 60: <
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000011,
    0b00001110,
    0b01111000,
    0b11100000,
    0b01111000,
    0b00001110,
    0b00000011,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 61: =
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b11111110,
    0b00000000,
    0b00000000,
    0b11111110,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 62: >
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b11000000,
    0b01110000,
    0b00011110,
    0b00000111,
    0b00011110,
    0b01110000,
    0b11000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 63: ?
    0b00000000,
    0b00000000,
    0b00111000,
    0b01101100,
    0b00000100,
    0b00001100,
    0b00011000,
    0b00110000,
    0b00110000,
    0b00000000,
    0b00110000,
    0b00110000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 64: @
    0b00000000,
    0b00000000,
    0b00111100,
    0b01100010,
    0b11000001,
    0b10001111,
    0b10010011,
    0b10110011,
    0b10110011,
    0b10010011,
    0b10001111,
    0b11000000,
    0b01110000,
    0b00011110,
    0b00000000,
    0b00000000
  },
  { // 65: A
    0b00000000,
    0b00000000,
    0b00111000,
    0b00111000,
    0b00101000,
    0b01101100,
    0b01000100,
    0b01000100,
    0b01111100,
    0b11000110,
    0b11000110,
    0b10000010,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 66: B
    0b00000000,
    0b00000000,
    0b11111100,
    0b11000110,
    0b11000011,
    0b11000110,
    0b11111100,
    0b11000110,
    0b11000011,
    0b11000011,
    0b11000110,
    0b11111100,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 67: C
    0b00000000,
    0b00000000,
    0b00011110,
    0b00110010,
    0b01100000,
    0b11000000,
    0b11000000,
    0b11000000,
    0b11000000,
    0b01100000,
    0b00110010,
    0b00011110,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 68: D
    0b00000000,
    0b00000000,
    0b11111000,
    0b11001100,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11001100,
    0b11111000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 69: E
    0b00000000,
    0b00000000,
    0b11111110,
    0b11000000,
    0b11000000,
    0b11000000,
    0b11111100,
    0b11000000,
    0b11000000,
    0b11000000,
    0b11000000,
    0b11111110,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  },
  { // 70: F
    0b00000000,
    0b00000000,
    0b11111110,
    0b11000000,
    0b11000000,
    0b11000000,
    0b11111100,
    0b11000000,
    0b11000000,
    0b11000000,
    0b11000000,
    0b11000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 71: G
    0b00000000,
    0b00000000,
    0b00111100,
    0b01100010,
    0b11000000,
    0b11000000,
    0b11001110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b01100110,
    0b00111100,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 72: H
    0b00000000,
    0b00000000,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11111110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 73: I
    0b00000000,
    0b00000000,
    0b01111110,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b01111110,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 74: J
    0b00000000,
    0b00000000,
    0b00111110,
    0b00000110,
    0b00000110,
    0b00000110,
    0b00000110,
    0b00000110,
    0b00000110,
    0b00000110,
    0b00000110,
    0b01001100,
    0b01111000,
    0b00000000,
    0b00000000,
    0b00000000
  },
  { // 75: K
    0b00000000,
    0b00000000,
    0b11000011,
    0b11000110,
    0b11001100,
    0b11011000,
    0b11110000,
    0b11010000,
    0b11011000,
    0b11001100,
    0b11000110,
    0b11000011,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 76: L
    0b00000000,
    0b00000000,
    0b11000000,
    0b11000000,
    0b11000000,
    0b11000000,
    0b11000000,
    0b11000000,
    0b11000000,
    0b11000000,
    0b11000000,
    0b11111110,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 77: M
    0b00000000,
    0b00000000,
    0b11000110,
    0b11000110,
    0b10101010,
    0b10101010,
    0b10010010,
    0b10010010,
    0b10000010,
    0b10000010,
    0b10000010,
    0b10000010,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 78: N
    0b00000000,
    0b00000000,
    0b11000010,
    0b11000010,
    0b11100010,
    0b10110010,
    0b10010010,
    0b10010010,
    0b10011010,
    0b10001110,
    0b10000110,
    0b10000110,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 79: O
    0b00000000,
    0b00000000,
    0b00111000,
    0b01101100,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b01101100,
    0b00111000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  },
  { // 80: P
    0b00000000,
    0b00000000,
    0b11111000,
    0b11001100,
    0b11000110,
    0b11000110,
    0b11001100,
    0b11111000,
    0b11000000,
    0b11000000,
    0b11000000,
    0b11000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 81: Q
    0b00000000,
    0b00000000,
    0b00111000,
    0b01101100,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b01101100,
    0b00111000,
    0b00001100,
    0b00000100,
    0b00000000,
    0b00000000
  }, 
  { // 82: R
    0b00000000,
    0b00000000,
    0b11111100,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11111100,
    0b11001100,
    0b11000100,
    0b11000110,
    0b11000010,
    0b11000011,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 83: S
    0b00000000,
    0b00000000,
    0b01111100,
    0b10000100,
    0b10000000,
    0b11000000,
    0b01110000,
    0b00011100,
    0b00000110,
    0b00000110,
    0b10001100,
    0b11111000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 84: T
    0b00000000,
    0b00000000,
    0b11111111,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  },
  { // 85: U
    0b00000000,
    0b00000000,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b01101100,
    0b00111000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 86: V
    0b00000000,
    0b00000000,
    0b10000010,
    0b10000010,
    0b11000110,
    0b01000100,
    0b01000100,
    0b01101100,
    0b00101000,
    0b00101000,
    0b00111000,
    0b00111000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 87: W
    0b00000000,
    0b00000000,
    0b10000001,
    0b10000001,
    0b10000001,
    0b10011001,
    0b10011001,
    0b01011010,
    0b01100110,
    0b01100110,
    0b01100110,
    0b01100110,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 88: X
    0b00000000,
    0b00000000,
    0b11000011,
    0b01000010,
    0b01100110,
    0b00111100,
    0b00011000,
    0b00111100,
    0b00100100,
    0b01100110,
    0b01000010,
    0b11000011,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 89: Y
    0b00000000,
    0b00000000,
    0b11000011,
    0b11000011,
    0b01100110,
    0b00100100,
    0b00111100,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  },
  { // 90: Z
    0b00000000,
    0b00000000,
    0b11111111,
    0b00000011,
    0b00000110,
    0b00001100,
    0b00011000,
    0b00110000,
    0b01100000,
    0b11000000,
    0b11000000,
    0b11111111,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 91: [
    0b00000000,
    0b00111000,
    0b00110000,
    0b00110000,
    0b00110000,
    0b00110000,
    0b00110000,
    0b00110000,
    0b00110000,
    0b00110000,
    0b00110000,
    0b00110000,
    0b00110000,
    0b00111000,
    0b00000000,
    0b00000000
  }, 
  { // 92: \ 
    0b00000000,
    0b00000000,
    0b10000000,
    0b11000000,
    0b01000000,
    0b01100000,
    0b00100000,
    0b00110000,
    0b00010000,
    0b00011000,
    0b00001000,
    0b00001100,
    0b00000100,
    0b00000110,
    0b00000000,
    0b00000000
  }, 
  { // 93: ]
    0b00000000,
    0b00011100,
    0b00001100,
    0b00001100,
    0b00001100,
    0b00001100,
    0b00001100,
    0b00001100,
    0b00001100,
    0b00001100,
    0b00001100,
    0b00001100,
    0b00001100,
    0b00011100,
    0b00000000,
    0b00000000
  }, 
  { // 94: ^
    0b00000000,
    0b00011000,
    0b00111100,
    0b01100110,
    0b11000011,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  },
  { // 95: _
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b11111111
  }, 
  { // 96: `
    0b00010000,
    0b00011000,
    0b00001000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 97: a
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b01111000,
    0b10000110,
    0b00000110,
    0b11111110,
    0b11000110,
    0b11000110,
    0b11001110,
    0b11111100,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 98: b
    0b00000000,
    0b11000000,
    0b11000000,
    0b11000000,
    0b11000000,
    0b11111100,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11001100,
    0b10111000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 99: c
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00011110,
    0b00110010,
    0b01100000,
    0b01100000,
    0b01100000,
    0b01100000,
    0b00110010,
    0b00011110,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  },
  { // 100: d
    0b00000000,
    0b00000110,
    0b00000110,
    0b00000110,
    0b00111110,
    0b01100110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b01100110,
    0b00111010,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 101: e
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00111110,
    0b01100011,
    0b11000011,
    0b11111111,
    0b11000000,
    0b11000000,
    0b01100010,
    0b00111110,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 102: f
    0b00000000,
    0b00001110,
    0b00010000,
    0b00010000,
    0b01111110,
    0b00010000,
    0b00010000,
    0b00010000,
    0b00010000,
    0b00010000,
    0b00010000,
    0b00010000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 103: g
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00111101,
    0b01100111,
    0b11000011,
    0b11000011,
    0b11000011,
    0b11000011,
    0b01100111,
    0b00111101,
    0b00000001,
    0b01000010,
    0b00111100,
    0b00000000
  }, 
  { // 104: h
    0b00000000,
    0b11000000,
    0b11000000,
    0b11000000,
    0b11000000,
    0b11011100,
    0b11100110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  },
  { // 105: i
    0b00000000,
    0b00011000,
    0b00011000,
    0b00000000,
    0b01111000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b01111110,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 106: j
    0b00000000,
    0b00001100,
    0b00001100,
    0b00000000,
    0b00111100,
    0b00001100,
    0b00001100,
    0b00001100,
    0b00001100,
    0b00001100,
    0b00001100,
    0b00001100,
    0b00001100,
    0b00011000,
    0b01110000,
    0b00000000
  }, 
  { // 107: k
    0b00000000,
    0b11000000,
    0b11000000,
    0b11000000,
    0b11000110,
    0b11001100,
    0b11111000,
    0b11111000,
    0b11001000,
    0b11001100,
    0b11000110,
    0b11000011,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 108: l
    0b00000000,
    0b01111000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00001110,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 109: m
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b11111100,
    0b11111110,
    0b10010010,
    0b10010010,
    0b10010010,
    0b10010010,
    0b10010010,
    0b10010010,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  },
  { // 110: n
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b11111100,
    0b11100110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b11000110,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 111: o
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00111100,
    0b01100110,
    0b11000011,
    0b11000011,
    0b11000011,
    0b11000011,
    0b01100110,
    0b00111100,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 112: p
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b10111100,
    0b11100110,
    0b11000011,
    0b11000011,
    0b11000011,
    0b11000011,
    0b11100110,
    0b11111100,
    0b11000000,
    0b11000000,
    0b11000000,
    0b00000000
  }, 
  { // 113: q
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00111101,
    0b01100111,
    0b11000011,
    0b11000011,
    0b11000011,
    0b11000011,
    0b01100111,
    0b00111111,
    0b00000011,
    0b00000011,
    0b00000011,
    0b00000000
  }, 
  { // 114: r
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b01101110,
    0b01110010,
    0b01100000,
    0b01100000,
    0b01100000,
    0b01100000,
    0b01100000,
    0b01100000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  },
  { // 115: s
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00011100,
    0b00100010,
    0b01100000,
    0b00110000,
    0b00001110,
    0b00000010,
    0b01000110,
    0b00111100,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 116: t
    0b00000000,
    0b00110000,
    0b00110000,
    0b11111110,
    0b00110000,
    0b00110000,
    0b00110000,
    0b00110000,
    0b00110000,
    0b00110000,
    0b00110000,
    0b00011110,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 117: u
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b11000011,
    0b11000011,
    0b11000011,
    0b11000011,
    0b11000011,
    0b11000011,
    0b01100011,
    0b00111101,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 118: v
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b10000010,
    0b11000110,
    0b01000100,
    0b01000100,
    0b01101100,
    0b00101000,
    0b00111000,
    0b00111000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 119: w
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b10000001,
    0b10000001,
    0b10000001,
    0b01011010,
    0b01011010,
    0b01100110,
    0b01100110,
    0b00100100,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  },
  { // 120: x
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b11000011,
    0b01100110,
    0b00100100,
    0b00011000,
    0b00011000,
    0b00100100,
    0b01100110,
    0b11000011,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 121: y
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b10000010,
    0b11000110,
    0b01000100,
    0b01000100,
    0b01101100,
    0b00101000,
    0b00111000,
    0b00111000,
    0b00010000,
    0b00110000,
    0b01100000,
    0b00000000
  }, 
  { // 122: z
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b01111110,
    0b00000110,
    0b00001100,
    0b00001000,
    0b00011000,
    0b00110000,
    0b01100000,
    0b01111110,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 123: {
    0b00000000,
    0b00001110,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00010000,
    0b01110000,
    0b00010000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00001110,
    0b00000000,
    0b00000000
  },
  { // 124: |
    0b00000000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00000000
  }, 
  { // 125: }
    0b00000000,
    0b01110000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00001000,
    0b00001110,
    0b00001000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b00011000,
    0b01110000,
    0b00000000,
    0b00000000
  }, 
  { // 126: ~
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b01110010,
    0b01001110,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
  }, 
  { // 127: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }, 
  { // 128: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }
};

const uint8_t FONT16_SYMBOL[16][16] = {  
  { // 0: filled circle
    0b00000000,
    0b00000000,
    0b00011000,
    0b00111100,
    0b00111100,
    0b01111110,
    0b01111110,
    0b11111111,
    0b11111111,
    0b01111110,
    0b01111110,
    0b00111100,
    0b00111100,
    0b00011000,
    0b00000000,
    0b00000000
  },
  { // 1: filled left half circle
    0b00000000,
    0b00000000,
    0b00000001,
    0b00000111,
    0b00001111,
    0b00011111,
    0b00011111,
    0b00111111,
    0b00111111,
    0b00011111,
    0b00011111,
    0b00001111,
    0b00000111,
    0b00000001,
    0b00000000,
    0b00000000
  },
  { // 2: filled right half circle
    0b00000000,
    0b00000000,
    0b10000000,
    0b11100000,
    0b11110000,
    0b11111000,
    0b11111000,
    0b11111100,
    0b11111100,
    0b11111000,
    0b11111000,
    0b11110000,
    0b11100000,
    0b10000000,
    0b00000000,
    0b00000000
  },
  { // 3: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  },
  { // 4: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  },
  { // 5: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  },
  { // 6: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  },
  { // 7: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  },
  { // 8: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  },
  { // 9: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  },
  { // 10: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  },
  { // 11: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  },
  { // 12: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  },
  { // 13: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  },
  { // 14: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  },
  { // 15: plain
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111,
    0b11111111
  }
};

void FONT16_separator (s_FRAME *frame, uint16_t color_back, bool over_back) {
  if (over_back) {
    for (uint32_t h = 0; h < 16; h = h + 1) {    
      frame->buffer[frame->wptr + h * frame->lfull] = color_back;
    }
  }

  frame->wptr = frame->wptr + 1;
}

void FONT16_display (s_FRAME *frame, uint8_t *symbol, uint16_t color_back, uint16_t color_font, bool over_back) {
  uint32_t w = frame->wptr;

  for (uint32_t h = 0; h < 16; h = h + 1) {
    uint8_t pattern = symbol[h];

    for (uint32_t l = 8; l > 0; l = l - 1) {
      if (pattern & 0b1) {
        frame->buffer[w + l - 1] = color_font;
      } else if (over_back) {
        frame->buffer[w + l - 1] = color_back;
      }
      pattern = pattern >> 1;
      wait_cycle(10);
    }

    w = w + frame->lfull;
  }  

  frame->wptr = frame->wptr + 8;
}