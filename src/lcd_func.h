/*
 * Copyright (c) 2015 - 2016 , Freescale Semiconductor, Inc.
 * Copyright 2016-2017 NXP
 * All rights reserved.
 *
 * THIS SOFTWARE IS PROVIDED BY NXP "AS IS" AND ANY EXPRESSED OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL NXP OR ITS CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
 * INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
 * STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
 * IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
 * THE POSSIBILITY OF SUCH DAMAGE.
 *
 * This Library was modified from LGDP4535 240x320 TFT controller driver
 * which was re-written from adafruit TFT library
 * For original code / licensing please refer to
 * https://github.com/adafruit/TFTLCD-Library
 *
 * Graphics library by ladyada/adafruit with init code from Rossum
 * MIT license
 * http://opensource.org/licenses/mit-license.php
 */


/***************/
/** LCD funcs **/
/***************/

#ifndef _LCD_FUNC_
#define _LCD_FUNC_

#include <stdint.h>
#include "S32K344_LPSPI.h"
#include "S32K344.h"

#include "app_cfg.h"
/************************SETUP*********************************************************************************/
#define SPI_LCD     /* To use SPI for LCD communication */
//#define RESISTIVETOUCH  /* To use resistive touch feature on 8-bit parallel LCD */
//#define KUMAN_K60   /* Different Resistive Touch Pin Assignment */
#define RESISTIVETOUCH_INV_X  /* To use new LCD w/ ILI9341 */

//#define rotation 0  /* Origin at upper left */
#if(TX_BOARD || INTRUDER_BOARD)
#define rotation 1  /* Origin at upper right */
#endif
//#define rotation 2  /* Origin at bottom right */

#if(RX_BOARD)
#define rotation 3  /* Origin at bottom left */
#endif
/*****************************************************************************/
/* FLEXRAM - Register layout Typedef */
typedef struct {
  volatile uint32_t RAMn[6];                             /* offset: 0x0 */
} FLEXRAM_Type, *FLEXRAM_MemMapPtr;

/* FLEXRAM - Peripheral instance base addresses */
/** Peripheral FLEXRAM base address */
#define FLEXRAM_BASE                            (0x14000000u)
/** Peripheral FLEXRAM base pointer */
#define FLEXRAM                                 ((FLEXRAM_Type *)FLEXRAM_BASE)
/** Array initializer of LMEM peripheral base addresses */
#define FLEXRAM_BASE_ADDRS                          { FLEXRAM_BASE }
/** Array initializer of LMEM peripheral base pointers */
#define FLEXRAM_BASE_PTRS                           { FLEXRAM }
/*****************************************************************************/

// Color definitions
#define BLACK           0x0000
#define BLUE            0x001F
#define RED             0xF800
#define GREEN           0x07E0
#define CYAN            0x07FF
#define MAGENTA         0xF81F
#define YELLOW          0xFFE0 
#define WHITE           0xFFFF

#define TFTWIDTH 240
#define TFTHEIGHT 320

#ifdef SPI_LCD
#define LCD_RS_to_0   IP_SIUL2->GPDO74 = 0 //PTD->PCOR = 1<<14
#define LCD_RS_to_1   IP_SIUL2->GPDO74 = 1 //PTD->PSOR = 1<<14
#endif

#ifndef SPI_LCD
#define LCD_D0_to_0   IP_SIUL2->GPDO75 = 0	//PTD->PCOR = 1<<13
#define LCD_D0_to_1   IP_SIUL2->GPDO75 = 1	//PTD->PSOR = 1<<13
#define LCD_D1_to_0   IP_SIUL2->GPDO74 = 0	//PTD->PCOR = 1<<14
#define LCD_D1_to_1   IP_SIUL2->GPDO74 = 1	//PTD->PSOR = 1<<14
#define LCD_D2_to_0   IP_SIUL2->GPDO98 = 0	//PTB->PCOR = 1<<8
#define LCD_D2_to_1   IP_SIUL2->GPDO98 = 1	//PTB->PSOR = 1<<8
#define LCD_D3_to_0   IP_SIUL2->GPDO99 = 0	//PTB->PCOR = 1<<9
#define LCD_D3_to_1   IP_SIUL2->GPDO99 = 1	//PTB->PSOR = 1<<9
#define LCD_D4_to_0   IP_SIUL2->GPDO2 = 0	//PTB->PCOR = 1<<10
#define LCD_D4_to_1   IP_SIUL2->GPDO2 = 1	//PTB->PSOR = 1<<10
#define LCD_D5_to_0   IP_SIUL2->GPDO3 = 0	//PTB->PCOR = 1<<11
#define LCD_D5_to_1   IP_SIUL2->GPDO3 = 1	//PTB->PSOR = 1<<11
#define LCD_D6_to_0   IP_SIUL2->GPDO1 = 0	//PTC->PCOR = 1<<10
#define LCD_D6_to_1   IP_SIUL2->GPDO1 = 1	//PTC->PSOR = 1<<10
#define LCD_D7_to_0   IP_SIUL2->GPDO0 = 0	//PTC->PCOR = 1<<11
#define LCD_D7_to_1   IP_SIUL2->GPDO0 = 1	//PTC->PSOR = 1<<11
#define LCD_nRD_to_0  IP_SIUL2->GPDO97 = 0	//PTD->PCOR = 1<<4
#define LCD_nRD_to_1  IP_SIUL2->GPDO97 = 1	//PTD->PSOR = 1<<4
#define LCD_nWR_to_0  IP_SIUL2->GPDO96 = 0	//PTB->PCOR = 1<<12
#define LCD_nWR_to_1  IP_SIUL2->GPDO96 = 1	//PTB->PSOR = 1<<12
#define LCD_RS_to_0   IP_SIUL2->GPDO13 = 0	//PTB->PCOR = 1<<0
#define LCD_RS_to_1   IP_SIUL2->GPDO13 = 1	//PTB->PSOR = 1<<0
#define LCD_nCS_to_0  IP_SIUL2->GPDO129 = 0	//PTB->PCOR = 1<<1
#define LCD_nCS_to_1  IP_SIUL2->GPDO129 = 1	//PTB->PSOR = 1<<1
#define LCD_nRST_to_0 IP_SIUL2->GPDO128 = 0	//PTA->PCOR = 1<<6
#define LCD_nRST_to_1 IP_SIUL2->GPDO128 = 1	//PTA->PSOR = 1<<6
#define WR_STROBE     toggle_nWR()
#define CS_IDLE       LCD_nCS_to_1
#define WR_IDLE       LCD_nWR_to_1
#define RD_IDLE       LCD_nRD_to_1
#define CS_ACTIVE     LCD_nCS_to_0
#endif

#define CD_DATA       LCD_RS_to_1
#define CD_COMMAND    LCD_RS_to_0

#ifdef KUMAN_K60
#define TOUCH_XP        PORTD->PCR[13]     /* PTD13 (D8: LCD_D0,  XL/X+) */
#define TOUCH_XP_to_in  PTD->PDDR &= 0xFFFFDFFF /* PTD13 (D8: LCD_D0,  XL/X+) */
#define TOUCH_XP_to_out PTD->PDDR |= 1<<13 /* PTD13 (D8: LCD_D0,  XL/X+) */
#define TOUCH_XP_to_0   PTD->PCOR = 1<<13  /* PTD13 (D8: LCD_D0,  XL/X+) */
#define TOUCH_XP_to_1   PTD->PSOR = 1<<13  /* PTD13 (D8: LCD_D0,  XL/X+) */
#define TOUCH_XM        PORTB->PCR[0]      /* PTB0  (A2: LCD_RS,  XR/X-) */
#define TOUCH_XM_to_0   PTB->PCOR = 1<<0   /* PTB0  (A2: LCD_RS,  XR/X-) */
#define TOUCH_XM_to_1   PTB->PSOR = 1<<0   /* PTB0  (A2: LCD_RS,  XR/X-) */
#define ADC_FOR_XM      ADC0               /* */
#define RUN_ADC_ON_XM   ADC0->SC1[0] = ADC_SC1_ADCH(4)  /* Strat conversion for ADC0_SE4 @PTB0 */
#define TOUCH_YP        PORTB->PCR[1]      /* PTB1 (A3: LCD_nCS, YU/Y+) */
#define TOUCH_YP_to_0   PTB->PCOR = 1<<1   /* PTB1 (A3: LCD_nCS, YU/Y+) */
#define TOUCH_YP_to_1   PTB->PSOR = 1<<1   /* PTB1 (A3: LCD_nCS, YU/Y+) */
#define ADC_FOR_YP      ADC0               /* */
#define RUN_ADC_ON_YP   ADC0->SC1[0] = ADC_SC1_ADCH(5)  /* Strat conversion for ADC0_SE5 @PTB1 */
#define TOUCH_YM        PORTD->PCR[14]     /* PTD14 (D9: LCD_D1,  YD/Y-) */
#define TOUCH_YM_to_0   PTD->PCOR = 1<<14  /* PTD14 (D9: LCD_D1,  YD/Y-) */
#define TOUCH_YM_to_1   PTD->PSOR = 1<<14 /* PTD14 (D9: LCD_D1,  YD/Y-) */
#else
#define TOUCH_XP        IP_PORTC->PCR[10]     /* PTC10 (D6: LCD_D6,  XL/X+) */
#define TOUCH_XP_to_in  PTC->PDDR &= 0xFFFFFBFF /* PTC10 (D6: LCD_D6,  XL/X+) */
#define TOUCH_XP_to_out PTC->PDDR |= 1<<10 /* PTC10 (D6: LCD_D6,  XL/X+) */
#define TOUCH_XP_to_0   PTC->PCOR = 1<<10  /* PTC10 (D6: LCD_D6,  XL/X+) */
#define TOUCH_XP_to_1   PTC->PSOR = 1<<10  /* PTC10 (D6: LCD_D6,  XL/X+) */
#define TOUCH_XM        PORTB->PCR[0]      /* PTB0  (A2: LCD_RS,  XR/X-) */
#define TOUCH_XM_to_0   PTB->PCOR = 1<<0   /* PTB0  (A2: LCD_RS,  XR/X-) */
#define TOUCH_XM_to_1   PTB->PSOR = 1<<0   /* PTB0  (A2: LCD_RS,  XR/X-) */
#define ADC_FOR_XM      ADC0               /* */
#define RUN_ADC_ON_XM   ADC0->SC1[0] = ADC_SC1_ADCH(4)  /* Strat conversion for ADC0_SE4 @PTB0 */
#define TOUCH_YP        PORTB->PCR[12]     /* PTB12 (A1: LCD_nWR, YU/Y+) */
#define TOUCH_YP_to_0   PTB->PCOR = 1<<12  /* PTB12 (A1: LCD_nWR, YU/Y+) */
#define TOUCH_YP_to_1   PTB->PSOR = 1<<12  /* PTB12 (A1: LCD_nWR, YU/Y+) */
#define ADC_FOR_YP      ADC1               /* */
#define RUN_ADC_ON_YP   ADC1->SC1[0] = ADC_SC1_ADCH(7)  /* Strat conversion for ADC1_SE7 @PTB12 */
#define TOUCH_YM        IP_PORTC->PCR[11]     /* PTC11 (D7: LCD_D7,  YD/Y-) */
#define TOUCH_YM_to_0   PTC->PCOR = 1<<11  /* PTC11 (D7: LCD_D7,  YD/Y-) */
#define TOUCH_YM_to_1   PTC->PSOR = 1<<11  /* PTC11 (D7: LCD_D7,  YD/Y-) */
#endif

#define swap(a, b) { int16_t t = a; a = b; b = t; }

void delay(uint32_t wait);
void toggle_nWR(void);
void writeData8(uint8_t data);
void writeData16(uint16_t data);
void write8(uint8_t d);
uint8_t read8(void);
void writeRegister16(uint16_t addr, uint16_t data);
void writeCommand8(uint8_t cmd);
void writeCommand16(uint16_t cmd);
uint32_t readReg(uint8_t addr);
void initDisplay(void);
void reset(void);
void setAddrWindow(int x1, int y1, int x2, int y2);
void setLR(void);
void flood(uint16_t color, uint32_t len);
void drawFastHLine(int16_t x, int16_t y, int16_t length, uint16_t color);
void drawFastVLine(int16_t x, int16_t y, int16_t length, uint16_t color);
void fillRect(int16_t x1, int16_t y1, int16_t w, int16_t h, uint16_t fillcolor);
void fillScreen(uint16_t color);
void drawPixel(int16_t x, int16_t y, uint16_t color);
uint16_t color565(uint8_t r, uint8_t g, uint8_t b);
void writeA16B3(uint16_t address, uint8_t ub, uint8_t mb, uint8_t lb);
void drawLine3Byte(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint8_t r, uint8_t g, uint8_t b);
void drawPixel3(int16_t x, int16_t y, uint8_t r, uint8_t g, uint8_t b);
void drawChar(int16_t x, int16_t y, char c, uint16_t fgcolor, uint16_t bgcolor, uint8_t size);
void drawString(int16_t x, int16_t y, char *c, uint16_t fgcolor, uint16_t bgcolor, uint8_t size);
void drawImage(uint16_t pos_x, uint16_t pos_y, uint16_t size_x, uint16_t size_y, const uint8_t * image);
void fillImage(const uint8_t * image);
void send_pixel(uint16_t pixel, const uint8_t * image);
void drawCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color);
void drawCircleHelper( int16_t x0, int16_t y0, int16_t r, uint8_t cornername, uint16_t color);
void fillCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color);
void fillCircleHelper(int16_t x0, int16_t y0, int16_t r, uint8_t cornername, int16_t delta, uint16_t color);
void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color);
void drawRoundRect(int16_t x, int16_t y, int16_t w, int16_t h, int16_t r, uint16_t color);
void fillRoundRect(int16_t x, int16_t y, int16_t w, int16_t h, int16_t r, uint16_t color);
void drawTriangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint16_t color);
void fillTriangle ( int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint16_t color);

void displayOff(void);
void displayOn(void);


#ifdef RESISTIVETOUCH
static void ResTouch_Active(void);
static void ResTouch_Inactive(void);
static uint16_t ResTouch_IsTouch(void);
static uint16_t ResTouch_GetX(void);
static uint16_t ResTouch_GetY(void);
uint8_t ResTouch_GetXY(uint16_t *x, uint16_t *y);
void Cal_ResTouch(void);
#endif

#endif  /* _LCD_FUNC_ */
