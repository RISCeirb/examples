/*
 * File: meuh.c
 * Created Date: 2023-03-31 02:58:56 pm
 * Author: Mathieu Escouteloup
 * -----
 * Last Modified: 2024-09-17 04:41:09 pm
 * Modified By: Mathieu Escouteloup
 * -----
 * License: See LICENSE.md
 * Copyright (c) 2024 HerdWare
 * -----
 * Description: 
 */


#include "meuh.h"


void main() {  
  uart_config(UART_MAIN, UART_ON, UART_D8, UART_PARITY_YES, UART_STOP_ONE, UART_IRQ_RX_NO, UART_IRQ_TX_NO, UART_BAUD_230400);  
  uart_tx_array(UART_MAIN, "\nStart meuhnitor example ...\n", 28);
  __uart_tx_wait_idle(UART_MAIN); 

  dbg_uart_string(UART_MAIN, "VGA: Initialize...", false);

  volatile uint32_t* MIG_0 = (volatile uint32_t*) 0x80000000;

  DISPLAY0->ADDR = 0x80000000;
  DISPLAY0->OFFSET = 0x003f4800;
  DISPLAY0->CONFIG = 0x00000303;  // Resolution 3 (1080p), Aligned, Enabled

  dbg_uart_string(UART_MAIN, "Init Meuhnitor...", false);
  meuh_init((volatile uint16_t*) 0x80000000, 2);

  meuh_text_line(0, true, true);
  meuh_text_ascii(0, "Start meuhnitor example ...", 0, MEUH_COLOR_FONT);

  meuh_info_init(1, MEUH_COLOR_BACK, MEUH_COLOR_FONT, false);
  meuh_info_update(1);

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
        meuh_text_line(0, true, true);
        meuh_text_ascii(0, i2c0_str, 0, MEUH_COLOR_FONT);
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
        meuh_text_line(0, true, true);
        meuh_text_ascii(0, i2c1_str, 0, MEUH_COLOR_FONT);
      }
      i2c1_cnt = i2c1_cnt + 1;
    }
  }
#endif

#if (BOARD_I2C_N >= 1)
#ifdef I2C0_ADT7420
  adt7420_init(I2C0, 0x3);
  uint8_t adt_temp[2];
  uint32_t adt_dec[3];
  uint8_t adt_error;
  uint8_t adt_str[16];
  uint16_t adt_color;
#endif
#endif

#if (BOARD_I2C_N >= 2)
#ifdef I2C1_HDC1080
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
#endif
#ifdef I2C1_TCN75A
  uint8_t tcn_temp[2];
  uint32_t tcn_dec[3];
  uint8_t tcn_error;
  uint8_t tcn_str[16];
  uint16_t tcn_color;
#endif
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
    meuh_info_update(1);

#if (BOARD_I2C_N >= 1)
#ifdef I2C0_ADT7420
    meuh_text_line(0, true, true);
    meuh_text_ascii(0, "Temperature (ADT7420): ", 0, MEUH_COLOR_FONT);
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

      meuh_text_ascii(0, adt_str, 0, adt_color);
      meuh_text_ascii(0, "C", 0, MEUH_COLOR_FONT);
    }   
#endif
#endif 

#if (BOARD_I2C_N >= 2)
#ifdef I2C1_HDC1080
    hdc_error = hdc1080_read_measure(I2C1, hdc_meas, hdc_wait);
    if (!hdc_error) {
      meuh_text_line(0, true, true);
      meuh_text_ascii(0, "Temperature (HDC1080): ", 0, MEUH_COLOR_FONT);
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

      meuh_text_ascii(0, hdc_str, 0, hdc_color);
      meuh_text_ascii(0, "C", 0, MEUH_COLOR_FONT);

      meuh_text_line(0, true, true);
      meuh_text_ascii(0, "Humidity (HDC1080): ", 0, MEUH_COLOR_FONT);
      __hdc1080_humidity_dec(hdc_meas, &hdc_dec_hum);
      sprintf(hdc_str, "%d%%", hdc_dec_hum);
      meuh_text_ascii(0, hdc_str, 0, COLOR_SKY);      
    } else {
      meuh_text_line(0, true, true);
      meuh_text_ascii(0, "No response (HDC1080).", 0, MEUH_COLOR_FONT);
      hdc_wait = hdc1080_calib_measure(I2C1, hdc_wait, 1000, hdc_meas);
    } 
#endif 
#ifdef I2C1_TCN75A
    tcn_error = tcn75a_read_temperature(I2C1, 0b111, tcn_temp);
    if (!tcn_error) {
      meuh_text_line(0, true, true);
      meuh_text_ascii(0, "Temperature (TCN75A): ", 0, MEUH_COLOR_FONT);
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

      meuh_text_ascii(0, tcn_str, 0, tcn_color);
      meuh_text_ascii(0, "C", 0, MEUH_COLOR_FONT);    
    } else {
      meuh_text_line(0, true, true);
      meuh_text_ascii(0, "No response (TCN75A).", 0, MEUH_COLOR_FONT);
    } 
#endif
#endif 
  }
}
