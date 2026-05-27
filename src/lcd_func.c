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


#include "lcd_func.h"
#include <stdio.h>
#include <stdlib.h>


#define WAIT 1

extern const uint8_t bkgd[];

static uint16_t ControllerType;

#ifdef RESISTIVETOUCH
static uint32_t ResCalAveMinX, ResCalAveMinY, ResCalAveMaxX, ResCalAveMaxY;
static uint32_t ResSlopeX, ResSlopeY;
#endif

#if( ( rotation % 2 ) == 0 )
static uint16_t _width = TFTWIDTH;
static uint16_t _height = TFTHEIGHT;
#else
static uint16_t _width = TFTHEIGHT;
static uint16_t _height = TFTWIDTH;
#endif


/* Array 0x34(4)        76543210 Bit#  */
/* Array Offset 0:0x18  ---**---       */
/*              1:0x14  ---*-*--       */
/*              2:0x12  ---*--*-       */
/*              3:0x7F  -*******       */
/*              4:0x10  ---*----       */
static const unsigned char font[] = {
    0x00, 0x00, 0x00, 0x00, 0x00,   /* 0x00 */
    0x3E, 0x5B, 0x4F, 0x5B, 0x3E,   /* 0x01 */
    0x3E, 0x6B, 0x4F, 0x6B, 0x3E,   /* 0x02 */
    0x1C, 0x3E, 0x7C, 0x3E, 0x1C,   /* 0x03 */
    0x18, 0x3C, 0x7E, 0x3C, 0x18,   /* 0x04 */
    0x1C, 0x57, 0x7D, 0x57, 0x1C,   /* 0x05 */
    0x1C, 0x5E, 0x7F, 0x5E, 0x1C,   /* 0x06 */
    0x00, 0x18, 0x3C, 0x18, 0x00,   /* 0x07 */
    0xFF, 0xE7, 0xC3, 0xE7, 0xFF,   /* 0x08 */
    0x00, 0x18, 0x24, 0x18, 0x00,   /* 0x09 */
    0xFF, 0xE7, 0xDB, 0xE7, 0xFF,   /* 0x0A */
    0x30, 0x48, 0x3A, 0x06, 0x0E,   /* 0x0B */
    0x26, 0x29, 0x79, 0x29, 0x26,   /* 0x0C */
    0x40, 0x7F, 0x05, 0x05, 0x07,   /* 0x0D */
    0x40, 0x7F, 0x05, 0x25, 0x3F,   /* 0x0E */
    0x5A, 0x3C, 0xE7, 0x3C, 0x5A,   /* 0x0F */
    0x7F, 0x3E, 0x1C, 0x1C, 0x08,   /* 0x10 */
    0x08, 0x1C, 0x1C, 0x3E, 0x7F,   /* 0x11 */
    0x14, 0x22, 0x7F, 0x22, 0x14,   /* 0x12 */
    0x5F, 0x5F, 0x00, 0x5F, 0x5F,   /* 0x13 */
    0x06, 0x09, 0x7F, 0x01, 0x7F,   /* 0x14 */
    0x00, 0x66, 0x89, 0x95, 0x6A,   /* 0x15 */
    0x60, 0x60, 0x60, 0x60, 0x60,   /* 0x16 */
    0x94, 0xA2, 0xFF, 0xA2, 0x94,   /* 0x17 */
    0x08, 0x04, 0x7E, 0x04, 0x08,   /* 0x18 */
    0x10, 0x20, 0x7E, 0x20, 0x10,   /* 0x19 */
    0x08, 0x08, 0x2A, 0x1C, 0x08,   /* 0x1A */
    0x08, 0x1C, 0x2A, 0x08, 0x08,   /* 0x1B */
    0x1E, 0x10, 0x10, 0x10, 0x10,   /* 0x1C */
    0x0C, 0x1E, 0x0C, 0x1E, 0x0C,   /* 0x1D */
    0x30, 0x38, 0x3E, 0x38, 0x30,   /* 0x1E */
    0x06, 0x0E, 0x3E, 0x0E, 0x06,   /* 0x1F */
    0x00, 0x00, 0x00, 0x00, 0x00,   /* 0x20 */
    0x00, 0x00, 0x5F, 0x00, 0x00,   /* 0x21 */
    0x00, 0x07, 0x00, 0x07, 0x00,   /* 0x22 */
    0x14, 0x7F, 0x14, 0x7F, 0x14,   /* 0x23 */
    0x24, 0x2A, 0x7F, 0x2A, 0x12,   /* 0x24 */
    0x23, 0x13, 0x08, 0x64, 0x62,   /* 0x25 */
    0x36, 0x49, 0x56, 0x20, 0x50,   /* 0x26 */
    0x00, 0x08, 0x07, 0x03, 0x00,   /* 0x27 */
    0x00, 0x1C, 0x22, 0x41, 0x00,   /* 0x28 */
    0x00, 0x41, 0x22, 0x1C, 0x00,   /* 0x29 */
    0x2A, 0x1C, 0x7F, 0x1C, 0x2A,   /* 0x2A */
    0x08, 0x08, 0x3E, 0x08, 0x08,   /* 0x2B */
    0x00, 0x80, 0x70, 0x30, 0x00,   /* 0x2C */
    0x08, 0x08, 0x08, 0x08, 0x08,   /* 0x2D */
    0x00, 0x00, 0x60, 0x60, 0x00,   /* 0x2E */
    0x20, 0x10, 0x08, 0x04, 0x02,   /* 0x2F */
    0x3E, 0x51, 0x49, 0x45, 0x3E,   /* 0x30 */
    0x00, 0x42, 0x7F, 0x40, 0x00,   /* 0x31 */
    0x72, 0x49, 0x49, 0x49, 0x46,   /* 0x32 */
    0x21, 0x41, 0x49, 0x4D, 0x33,   /* 0x33 */
    0x18, 0x14, 0x12, 0x7F, 0x10,   /* 0x34 */
    0x27, 0x45, 0x45, 0x45, 0x39,   /* 0x35 */
    0x3C, 0x4A, 0x49, 0x49, 0x31,   /* 0x36 */
    0x41, 0x21, 0x11, 0x09, 0x07,   /* 0x37 */
    0x36, 0x49, 0x49, 0x49, 0x36,   /* 0x38 */
    0x46, 0x49, 0x49, 0x29, 0x1E,   /* 0x39 */
    0x00, 0x00, 0x14, 0x00, 0x00,   /* 0x3A */
    0x00, 0x40, 0x34, 0x00, 0x00,   /* 0x3B */
    0x00, 0x08, 0x14, 0x22, 0x41,   /* 0x3C */
    0x14, 0x14, 0x14, 0x14, 0x14,   /* 0x3D */
    0x00, 0x41, 0x22, 0x14, 0x08,   /* 0x3E */
    0x02, 0x01, 0x59, 0x09, 0x06,   /* 0x3F */
    0x3E, 0x41, 0x5D, 0x59, 0x4E,   /* 0x40 */
    0x7C, 0x12, 0x11, 0x12, 0x7C,   /* 0x41 */
    0x7F, 0x49, 0x49, 0x49, 0x36,   /* 0x42 */
    0x3E, 0x41, 0x41, 0x41, 0x22,   /* 0x43 */
    0x7F, 0x41, 0x41, 0x41, 0x3E,   /* 0x44 */
    0x7F, 0x49, 0x49, 0x49, 0x41,   /* 0x45 */
    0x7F, 0x09, 0x09, 0x09, 0x01,   /* 0x46 */
    0x3E, 0x41, 0x41, 0x51, 0x73,   /* 0x47 */
    0x7F, 0x08, 0x08, 0x08, 0x7F,   /* 0x48 */
    0x00, 0x41, 0x7F, 0x41, 0x00,   /* 0x49 */
    0x20, 0x40, 0x41, 0x3F, 0x01,   /* 0x4A */
    0x7F, 0x08, 0x14, 0x22, 0x41,   /* 0x4B */
    0x7F, 0x40, 0x40, 0x40, 0x40,   /* 0x4C */
    0x7F, 0x02, 0x1C, 0x02, 0x7F,   /* 0x4D */
    0x7F, 0x04, 0x08, 0x10, 0x7F,   /* 0x4E */
    0x3E, 0x41, 0x41, 0x41, 0x3E,   /* 0x4F */
    0x7F, 0x09, 0x09, 0x09, 0x06,   /* 0x50 */
    0x3E, 0x41, 0x51, 0x21, 0x5E,   /* 0x51 */
    0x7F, 0x09, 0x19, 0x29, 0x46,   /* 0x52 */
    0x26, 0x49, 0x49, 0x49, 0x32,   /* 0x53 */
    0x03, 0x01, 0x7F, 0x01, 0x03,   /* 0x54 */
    0x3F, 0x40, 0x40, 0x40, 0x3F,   /* 0x55 */
    0x1F, 0x20, 0x40, 0x20, 0x1F,   /* 0x56 */
    0x3F, 0x40, 0x38, 0x40, 0x3F,   /* 0x57 */
    0x63, 0x14, 0x08, 0x14, 0x63,   /* 0x58 */
    0x03, 0x04, 0x78, 0x04, 0x03,   /* 0x59 */
    0x61, 0x59, 0x49, 0x4D, 0x43,   /* 0x5A */
    0x00, 0x7F, 0x41, 0x41, 0x41,   /* 0x5B */
    0x02, 0x04, 0x08, 0x10, 0x20,   /* 0x5C */
    0x00, 0x41, 0x41, 0x41, 0x7F,   /* 0x5D */
    0x04, 0x02, 0x01, 0x02, 0x04,   /* 0x5E */
    0x40, 0x40, 0x40, 0x40, 0x40,   /* 0x5F */
    0x00, 0x03, 0x07, 0x08, 0x00,   /* 0x60 */
    0x20, 0x54, 0x54, 0x78, 0x40,   /* 0x61 */
    0x7F, 0x28, 0x44, 0x44, 0x38,   /* 0x62 */
    0x38, 0x44, 0x44, 0x44, 0x28,   /* 0x63 */
    0x38, 0x44, 0x44, 0x28, 0x7F,   /* 0x64 */
    0x38, 0x54, 0x54, 0x54, 0x18,   /* 0x65 */
    0x00, 0x08, 0x7E, 0x09, 0x02,   /* 0x66 */
    0x18, 0xA4, 0xA4, 0x9C, 0x78,   /* 0x67 */
    0x7F, 0x08, 0x04, 0x04, 0x78,   /* 0x68 */
    0x00, 0x44, 0x7D, 0x40, 0x00,   /* 0x69 */
    0x20, 0x40, 0x40, 0x3D, 0x00,   /* 0x6A */
    0x7F, 0x10, 0x28, 0x44, 0x00,   /* 0x6B */
    0x00, 0x41, 0x7F, 0x40, 0x00,   /* 0x6C */
    0x7C, 0x04, 0x78, 0x04, 0x78,   /* 0x6D */
    0x7C, 0x08, 0x04, 0x04, 0x78,   /* 0x6E */
    0x38, 0x44, 0x44, 0x44, 0x38,   /* 0x6F */
    0xFC, 0x18, 0x24, 0x24, 0x18,   /* 0x70 */
    0x18, 0x24, 0x24, 0x18, 0xFC,   /* 0x71 */
    0x7C, 0x08, 0x04, 0x04, 0x08,   /* 0x72 */
    0x48, 0x54, 0x54, 0x54, 0x24,   /* 0x73 */
    0x04, 0x04, 0x3F, 0x44, 0x24,   /* 0x74 */
    0x3C, 0x40, 0x40, 0x20, 0x7C,   /* 0x75 */
    0x1C, 0x20, 0x40, 0x20, 0x1C,   /* 0x76 */
    0x3C, 0x40, 0x30, 0x40, 0x3C,   /* 0x77 */
    0x44, 0x28, 0x10, 0x28, 0x44,   /* 0x78 */
    0x4C, 0x90, 0x90, 0x90, 0x7C,   /* 0x79 */
    0x44, 0x64, 0x54, 0x4C, 0x44,   /* 0x7A */
    0x00, 0x08, 0x36, 0x41, 0x00,   /* 0x7B */
    0x00, 0x00, 0x77, 0x00, 0x00,   /* 0x7C */
    0x00, 0x41, 0x36, 0x08, 0x00,   /* 0x7D */
    0x02, 0x01, 0x02, 0x04, 0x02,   /* 0x7E */
    0x3C, 0x26, 0x23, 0x26, 0x3C,   /* 0x7F */
    0x1E, 0xA1, 0xA1, 0x61, 0x12,   /* 0x80 */
    0x3A, 0x40, 0x40, 0x20, 0x7A,   /* 0x81 */
    0x38, 0x54, 0x54, 0x55, 0x59,
    0x21, 0x55, 0x55, 0x79, 0x41,
    0x21, 0x54, 0x54, 0x78, 0x41,
    0x21, 0x55, 0x54, 0x78, 0x40,
    0x20, 0x54, 0x55, 0x79, 0x40,
    0x0C, 0x1E, 0x52, 0x72, 0x12,
    0x39, 0x55, 0x55, 0x55, 0x59,
    0x39, 0x54, 0x54, 0x54, 0x59,
    0x39, 0x55, 0x54, 0x54, 0x58,
    0x00, 0x00, 0x45, 0x7C, 0x41,
    0x00, 0x02, 0x45, 0x7D, 0x42,
    0x00, 0x01, 0x45, 0x7C, 0x40,
    0xF0, 0x29, 0x24, 0x29, 0xF0,
    0xF0, 0x28, 0x25, 0x28, 0xF0,
    0x7C, 0x54, 0x55, 0x45, 0x00,
    0x20, 0x54, 0x54, 0x7C, 0x54,
    0x7C, 0x0A, 0x09, 0x7F, 0x49,
    0x32, 0x49, 0x49, 0x49, 0x32,
    0x32, 0x48, 0x48, 0x48, 0x32,
    0x32, 0x4A, 0x48, 0x48, 0x30,
    0x3A, 0x41, 0x41, 0x21, 0x7A,
    0x3A, 0x42, 0x40, 0x20, 0x78,
    0x00, 0x9D, 0xA0, 0xA0, 0x7D,
    0x39, 0x44, 0x44, 0x44, 0x39,
    0x3D, 0x40, 0x40, 0x40, 0x3D,
    0x3C, 0x24, 0xFF, 0x24, 0x24,
    0x48, 0x7E, 0x49, 0x43, 0x66,
    0x2B, 0x2F, 0xFC, 0x2F, 0x2B,
    0xFF, 0x09, 0x29, 0xF6, 0x20,
    0xC0, 0x88, 0x7E, 0x09, 0x03,
    0x20, 0x54, 0x54, 0x79, 0x41,
    0x00, 0x00, 0x44, 0x7D, 0x41,
    0x30, 0x48, 0x48, 0x4A, 0x32,
    0x38, 0x40, 0x40, 0x22, 0x7A,
    0x00, 0x7A, 0x0A, 0x0A, 0x72,
    0x7D, 0x0D, 0x19, 0x31, 0x7D,
    0x26, 0x29, 0x29, 0x2F, 0x28,
    0x26, 0x29, 0x29, 0x29, 0x26,
    0x30, 0x48, 0x4D, 0x40, 0x20,
    0x38, 0x08, 0x08, 0x08, 0x08,
    0x08, 0x08, 0x08, 0x08, 0x38,
    0x2F, 0x10, 0xC8, 0xAC, 0xBA,
    0x2F, 0x10, 0x28, 0x34, 0xFA,
    0x00, 0x00, 0x7B, 0x00, 0x00,
    0x08, 0x14, 0x2A, 0x14, 0x22,
    0x22, 0x14, 0x2A, 0x14, 0x08,
    0xAA, 0x00, 0x55, 0x00, 0xAA,
    0xAA, 0x55, 0xAA, 0x55, 0xAA,
    0x00, 0x00, 0x00, 0xFF, 0x00,
    0x10, 0x10, 0x10, 0xFF, 0x00,
    0x14, 0x14, 0x14, 0xFF, 0x00,
    0x10, 0x10, 0xFF, 0x00, 0xFF,
    0x10, 0x10, 0xF0, 0x10, 0xF0,
    0x14, 0x14, 0x14, 0xFC, 0x00,
    0x14, 0x14, 0xF7, 0x00, 0xFF,
    0x00, 0x00, 0xFF, 0x00, 0xFF,
    0x14, 0x14, 0xF4, 0x04, 0xFC,
    0x14, 0x14, 0x17, 0x10, 0x1F,
    0x10, 0x10, 0x1F, 0x10, 0x1F,
    0x14, 0x14, 0x14, 0x1F, 0x00,
    0x10, 0x10, 0x10, 0xF0, 0x00,
    0x00, 0x00, 0x00, 0x1F, 0x10,
    0x10, 0x10, 0x10, 0x1F, 0x10,
    0x10, 0x10, 0x10, 0xF0, 0x10,
    0x00, 0x00, 0x00, 0xFF, 0x10,
    0x10, 0x10, 0x10, 0x10, 0x10,
    0x10, 0x10, 0x10, 0xFF, 0x10,
    0x00, 0x00, 0x00, 0xFF, 0x14,
    0x00, 0x00, 0xFF, 0x00, 0xFF,
    0x00, 0x00, 0x1F, 0x10, 0x17,
    0x00, 0x00, 0xFC, 0x04, 0xF4,
    0x14, 0x14, 0x17, 0x10, 0x17,
    0x14, 0x14, 0xF4, 0x04, 0xF4,
    0x00, 0x00, 0xFF, 0x00, 0xF7,
    0x14, 0x14, 0x14, 0x14, 0x14,
    0x14, 0x14, 0xF7, 0x00, 0xF7,
    0x14, 0x14, 0x14, 0x17, 0x14,
    0x10, 0x10, 0x1F, 0x10, 0x1F,
    0x14, 0x14, 0x14, 0xF4, 0x14,
    0x10, 0x10, 0xF0, 0x10, 0xF0,
    0x00, 0x00, 0x1F, 0x10, 0x1F,
    0x00, 0x00, 0x00, 0x1F, 0x14,
    0x00, 0x00, 0x00, 0xFC, 0x14,
    0x00, 0x00, 0xF0, 0x10, 0xF0,
    0x10, 0x10, 0xFF, 0x10, 0xFF,
    0x14, 0x14, 0x14, 0xFF, 0x14,
    0x10, 0x10, 0x10, 0x1F, 0x00,
    0x00, 0x00, 0x00, 0xF0, 0x10,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xF0, 0xF0, 0xF0, 0xF0, 0xF0,
    0xFF, 0xFF, 0xFF, 0x00, 0x00,
    0x00, 0x00, 0x00, 0xFF, 0xFF,
    0x0F, 0x0F, 0x0F, 0x0F, 0x0F,
    0x38, 0x44, 0x44, 0x38, 0x44,
    0x7C, 0x2A, 0x2A, 0x3E, 0x14,
    0x7E, 0x02, 0x02, 0x06, 0x06,
    0x02, 0x7E, 0x02, 0x7E, 0x02,
    0x63, 0x55, 0x49, 0x41, 0x63,
    0x38, 0x44, 0x44, 0x3C, 0x04,
    0x40, 0x7E, 0x20, 0x1E, 0x20,
    0x06, 0x02, 0x7E, 0x02, 0x02,
    0x99, 0xA5, 0xE7, 0xA5, 0x99,
    0x1C, 0x2A, 0x49, 0x2A, 0x1C,
    0x4C, 0x72, 0x01, 0x72, 0x4C,
    0x30, 0x4A, 0x4D, 0x4D, 0x30,
    0x30, 0x48, 0x78, 0x48, 0x30,
    0xBC, 0x62, 0x5A, 0x46, 0x3D,
    0x3E, 0x49, 0x49, 0x49, 0x00,
    0x7E, 0x01, 0x01, 0x01, 0x7E,
    0x2A, 0x2A, 0x2A, 0x2A, 0x2A,
    0x44, 0x44, 0x5F, 0x44, 0x44,
    0x40, 0x51, 0x4A, 0x44, 0x40,
    0x40, 0x44, 0x4A, 0x51, 0x40,
    0x00, 0x00, 0xFF, 0x01, 0x03,
    0xE0, 0x80, 0xFF, 0x00, 0x00,
    0x08, 0x08, 0x6B, 0x6B, 0x08,
    0x36, 0x12, 0x36, 0x24, 0x36,
    0x06, 0x0F, 0x09, 0x0F, 0x06,
    0x00, 0x00, 0x18, 0x18, 0x00,
    0x00, 0x00, 0x10, 0x10, 0x00,
    0x30, 0x40, 0xFF, 0x01, 0x01,
    0x00, 0x1F, 0x01, 0x01, 0x1E,
    0x00, 0x19, 0x1D, 0x17, 0x12,
    0x00, 0x3C, 0x3C, 0x3C, 0x3C,
    0x00, 0x00, 0x00, 0x00, 0x00,
};


void delay(volatile uint32_t wait)
{
    while(wait--);
}

void writeRegister16(uint16_t addr, uint16_t data) 
{
    writeCommand16(addr);
    writeData16(data);
}

void writeData8(uint8_t data)
{
    LCD_RS_to_1; /* RS up during data */
    write8(data);
}

void writeData16(uint16_t data)
{
    LCD_RS_to_1; /* RS up during data */
    write8((uint8_t)(data>>8));
    write8((uint8_t)data);
}

void writeCommand8(uint8_t cmd) 
{
    LCD_RS_to_0; /* RS dn during cmd */
    write8(cmd);
}

void writeCommand16(uint16_t cmd) 
{
    LCD_RS_to_0; /* RS dn during cmd */
    write8(cmd >> 8);
    write8(cmd);
}

#ifdef SPI_LCD
void write8(uint8_t Val)
{
    uint32_t dummy;

    IP_LPSPI_1->TDR = Val;   /* Push data into FIFO */
    while((IP_LPSPI_1->SR & LPSPI_SR_FCF_MASK) == 0); /* Wait for Transfer Complete Flag */
    IP_LPSPI_1->SR |= LPSPI_SR_TCF_MASK  /* Clear Transfer Complete Flag */
                   |  LPSPI_SR_FCF_MASK  /* Clear Frame Complete Flag */
                   |  LPSPI_SR_WCF_MASK; /* Clear Word Complete Flag */
    dummy = IP_LPSPI_1->RDR;
}

void reset(void)
{
}

uint32_t readReg(uint8_t addr)
{
    uint32_t WriteData, RegVal = addr;

    WriteData = IP_LPSPI_1->TCR;
    WriteData &= ~LPSPI_TCR_FRAMESZ_MASK; /* Clear FRAMESZ field */
    WriteData |=  LPSPI_TCR_FRAMESZ(31);  /* FRAMESZ=31: Frame size is 31+1 = 32bit  */
    IP_LPSPI_1->TCR = WriteData;
    LCD_RS_to_0;                          /* RS dn during cmd */
    IP_LPSPI_1->TDR = RegVal<<24;         /* Push data into FIFO */
    while((IP_LPSPI_1->SR & LPSPI_SR_TCF_MASK) == 0); /* Wait for Transfer Complete Flag */
    IP_LPSPI_1->SR |= LPSPI_SR_TCF_MASK   /* Clear Transfer Complete Flag */
                   |  LPSPI_SR_FCF_MASK   /* Clear Frame Complete Flag */
                   |  LPSPI_SR_WCF_MASK;  /* Clear Word Complete Flag */
    RegVal = IP_LPSPI_1->RDR;
    WriteData = IP_LPSPI_1->TCR;
    WriteData &= ~LPSPI_TCR_FRAMESZ_MASK; /* Clear FRAMESZ field */
    WriteData |=  LPSPI_TCR_FRAMESZ(7);   /* FRAMESZ=7: Frame size is 7+1 = 8bit  */
    IP_LPSPI_1->TCR = WriteData;
    return( RegVal );
}
#endif

#ifndef SPI_LCD
void reset(void)
{
  uint8_t i;

	CS_IDLE;
//	CD_DATA;
	WR_IDLE;
	RD_IDLE;

//	if (_reset) {
//		digitalWrite(_reset, LOW);
	LCD_nRST_to_0;
	delay(10000); /* wait for 20ms */ 
//		digitalWrite(_reset, HIGH);
//	}
	LCD_nRST_to_1;
	delay(100000); /* wait for 20ms */

	// Data transfer sync
	CS_ACTIVE;
	CD_COMMAND;
	write8(0x00);
	for ( i=0; i<3; i++ ) WR_STROBE; // Three extra 0x00s
//	CS_IDLE;
}

void toggle_nWR(void)
{
  LCD_nWR_to_0;
  delay(WAIT);
  LCD_nWR_to_1;
  delay(WAIT);
}

void write8(uint8_t d)
{
  LCD_nWR_to_0;
  if(d & 0x80) { LCD_D7_to_1; } else { LCD_D7_to_0; }
  if(d & 0x40) { LCD_D6_to_1; } else { LCD_D6_to_0; }
  if(d & 0x20) { LCD_D5_to_1; } else { LCD_D5_to_0; }
  if(d & 0x10) { LCD_D4_to_1; } else { LCD_D4_to_0; }
  if(d & 0x08) { LCD_D3_to_1; } else { LCD_D3_to_0; }
  if(d & 0x04) { LCD_D2_to_1; } else { LCD_D2_to_0; }
  if(d & 0x02) { LCD_D1_to_1; } else { LCD_D1_to_0; }
  if(d & 0x01) { LCD_D0_to_1; } else { LCD_D0_to_0; }
  delay(WAIT);
  LCD_nWR_to_1;
  delay(WAIT);
}

uint8_t read8(void)
{
  uint8_t PortVal = 0;

  LCD_nRD_to_0; /* RD dn */
  delay(WAIT); /* wait */
  if( SIUL2->GPDI109 == 1 ) PortVal |= 0x01;	//  if( ( (PTD->PDIR>>13) & 1 ) == 1 ) PortVal |= 0x01;
  if( SIUL2->GPDI110 == 1 ) PortVal |= 0x02;	//  if( ( (PTD->PDIR>>14) & 1 ) == 1 ) PortVal |= 0x02;
  if( SIUL2->GPDI40 == 1 ) PortVal |= 0x04;		//  if( ( (PTB->PDIR>>8)  & 1 ) == 1 ) PortVal |= 0x04;
  if( SIUL2->GPDI41 == 1 ) PortVal |= 0x08;		//  if( ( (PTB->PDIR>>9)  & 1 ) == 1 ) PortVal |= 0x08;
  if( SIUL2->GPDI42 == 1 ) PortVal |= 0x10;		//  if( ( (PTB->PDIR>>10) & 1 ) == 1 ) PortVal |= 0x10;
  if( SIUL2->GPDI43 == 1 ) PortVal |= 0x20;		//  if( ( (PTB->PDIR>>11) & 1 ) == 1 ) PortVal |= 0x20;
  if( SIUL2->GPDI74 == 1 ) PortVal |= 0x40;		//  if( ( (PTC->PDIR>>10) & 1 ) == 1 ) PortVal |= 0x40;
  if( SIUL2->GPDI75 == 1 ) PortVal |= 0x80;		//  if( ( (PTC->PDIR>>11) & 1 ) == 1 ) PortVal |= 0x80;
  LCD_nRD_to_1; /* RD up */
  delay(WAIT); /* wait */

  return(PortVal);
}

uint32_t readReg(uint8_t addr)
{
  uint32_t readData32 = 0;

  LCD_nCS_to_0; /* CS dn */
  LCD_RS_to_0; /* RS dn during cmd */
  LCD_nRD_to_1; /* RD up */
  LCD_nWR_to_0; /* WR dn */
  delay(WAIT); /* wait */
  write8(addr);
  delay(WAIT); /* wait */
  LCD_nWR_to_1;
  delay(WAIT); /* wait */

  SIUL2->MSCR[75] = SIUL2_MSCR_IBE(1); /* Set GPIO direction as input for PTD13 (LCD_D0) */
  SIUL2->MSCR[74] = SIUL2_MSCR_IBE(1); /* Set GPIO direction as input for PTD14 (LCD_D1) */
  SIUL2->MSCR[98] = SIUL2_MSCR_IBE(1); /* Set GPIO direction as input for PTB8  (LCD_D2) */
  SIUL2->MSCR[99] = SIUL2_MSCR_IBE(1); /* Set GPIO direction as input for PTB9  (LCD_D3) */
  SIUL2->MSCR[2] = SIUL2_MSCR_IBE(1);  /* Set GPIO direction as input for PTB10 (LCD_D4) */
  SIUL2->MSCR[3] = SIUL2_MSCR_IBE(1);  /* Set GPIO direction as input for PTB11 (LCD_D5) */
  SIUL2->MSCR[1] = SIUL2_MSCR_IBE(1);  /* Set GPIO direction as input for PTC10 (LCD_D6) */
  SIUL2->MSCR[0] = SIUL2_MSCR_IBE(1);  /* Set GPIO direction as input for PTC11 (LCD_D7) */

  LCD_nWR_to_1; /* WR up */
  LCD_RS_to_1;  /* RS dn during data */
  readData32 |= read8();
  readData32 <<= 8;
  readData32 |= read8();
  readData32 <<= 8;
  readData32 |= read8();
  readData32 <<= 8;
  readData32 |= read8();

  SIUL2->MSCR[75] = SIUL2_MSCR_OBE(1); /* Set GPIO direction as output for PTD13 (LCD_D0) */
  SIUL2->MSCR[74] = SIUL2_MSCR_OBE(1); /* Set GPIO direction as output for PTD14 (LCD_D1) */
  SIUL2->MSCR[98] = SIUL2_MSCR_OBE(1); /* Set GPIO direction as output for PTB8  (LCD_D2) */
  SIUL2->MSCR[99] = SIUL2_MSCR_OBE(1); /* Set GPIO direction as output for PTB9  (LCD_D3) */
  SIUL2->MSCR[2] = SIUL2_MSCR_OBE(1);  /* Set GPIO direction as output for PTB10 (LCD_D4) */
  SIUL2->MSCR[3] = SIUL2_MSCR_OBE(1);  /* Set GPIO direction as output for PTB11 (LCD_D5) */
  SIUL2->MSCR[1] = SIUL2_MSCR_OBE(1);  /* Set GPIO direction as output for PTC10 (LCD_D6) */
  SIUL2->MSCR[0] = SIUL2_MSCR_OBE(1);  /* Set GPIO direction as output for PTC11 (LCD_D7) */

  return(readData32);
}
#endif

/* initalize display */
void initDisplay(void)
{
    LCD_RS_to_0;
    LCD_RS_to_1;

    reset();
    ControllerType = (uint16_t)readReg(0x09);
    if(ControllerType == 0x9325)
    {
        //************* Start Initial Sequence **********//
        writeRegister16(0x01, 0x0100); /* set SS and SM bit */
        writeRegister16(0x02, 0x0700); /* set 1 line inversion */
        switch(rotation)
        {
            default:
                writeRegister16(0x03, 0x1030); /* Entry Mode: ORG=0, ID=3, AM=0 */
                break;
            case 1:
                writeRegister16(0x03, 0x1028); /* Entry Mode: ORG=0, ID=2, AM=1 */
                break;
            case 2:
                writeRegister16(0x03, 0x1000); /* Entry Mode: ORG=0, ID=0, AM=0 */
                break;
            case 3:
                writeRegister16(0x03, 0x1018); /* Entry Mode: ORG=0, ID=1, AM=1 */
                break;
        }
        writeRegister16(0x04, 0x0000); // Resize register
        writeRegister16(0x08, 0x0207); // set the back porch and front porch
        writeRegister16(0x09, 0x0000); // set non-display area refresh cycle ISC[3:0]
        writeRegister16(0x0A, 0x0000); // FMARK function
        writeRegister16(0x0C, 0x0000); // RGB interface setting
        writeRegister16(0x0D, 0x0000); // Frame marker Position
        writeRegister16(0x0F, 0x0000); // RGB interface polarity
        //*************Power On sequence ****************//
        writeRegister16(0x10, 0x0000); // SAP, BT[3:0], AP, DSTB, SLP, STB
        writeRegister16(0x11, 0x0007); // DC1[2:0], DC0[2:0], VC[2:0]
        writeRegister16(0x12, 0x0000); // VREG1OUT voltage
        writeRegister16(0x13, 0x0000); // VDV[4:0] for VCOM amplitude
        writeRegister16(0x07, 0x0001);
        delay(20000); // Dis-charge capacitor power voltage
        writeRegister16(0x10, 0x1490); // SAP, BT[3:0], AP, DSTB, SLP, STB
        writeRegister16(0x11, 0x0227); // DC1[2:0], DC0[2:0], VC[2:0]
        delay(5000); // Delay 50ms
        writeRegister16(0x12, 0x001C); // Internal reference voltage= Vci;
        delay(5000); // Delay 50ms
        writeRegister16(0x13, 0x1A00); // Set VDV[4:0] for VCOM amplitude
        writeRegister16(0x29, 0x0025); // Set VCM[5:0] for VCOMH
        writeRegister16(0x2B, 0x000C); // Set Frame Rate
        delay(5000); // Delay 50ms
        writeRegister16(0x20, 0x0000); // GRAM horizontal Address
        writeRegister16(0x21, 0x0000); // GRAM Vertical Address
        // ----------- Adjust the Gamma Curve ----------//
        writeRegister16(0x30, 0x0000);
        writeRegister16(0x31, 0x0506);
        writeRegister16(0x32, 0x0104);
        writeRegister16(0x35, 0x0207);
        writeRegister16(0x36, 0x000F);
        writeRegister16(0x37, 0x0306);
        writeRegister16(0x38, 0x0102);
        writeRegister16(0x39, 0x0707);
        writeRegister16(0x3C, 0x0702);
        writeRegister16(0x3D, 0x1604);
        //------------------ Set GRAM area ---------------//
        writeRegister16(0x50, 0x0000); // Horizontal GRAM Start Address
        writeRegister16(0x51, 0x00EF); // Horizontal GRAM End Address
        writeRegister16(0x52, 0x0000); // Vertical GRAM Start Address
        writeRegister16(0x53, 0x013F); // Vertical GRAM Start Address
        writeRegister16(0x60, 0xA700); // Gate Scan Line
        writeRegister16(0x61, 0x0001); // NDL,VLE, REV
        writeRegister16(0x6A, 0x0000);
        //-------------- Partial Display Control ---------//
        writeRegister16(0x80, 0x0000);
        writeRegister16(0x81, 0x0000);
        writeRegister16(0x82, 0x0000);
        writeRegister16(0x83, 0x0000);
        writeRegister16(0x84, 0x0000);
        writeRegister16(0x85, 0x0000);
        //-------------- Panel Control -------------------//
        writeRegister16(0x90, 0x0010);
        writeRegister16(0x92, 0x0600); // set scrolling line
        writeRegister16(0x07, 0x0133); // 262K color and display ON
        delay(1000000);
    }
    else if(ControllerType ==  0x4535)
    {
        writeRegister16(0x15, 0x0030); /* Set the internal vcore voltage */
        writeRegister16(0x9A, 0x0010); /* Start internal OSC */
        writeRegister16(0x11, 0x0020); /* set SS and SM bit */
        writeRegister16(0x10, 0x3428); /* set 1 line inversion */
        writeRegister16(0x12, 0x0002); /* set GRAM write direction and BGR=1 */
        writeRegister16(0x13, 0x1038); /* Resize register */
        delay(4000);  // TFTLCD_DELAY, 40,
        writeRegister16(0x12, 0x0012); /* set the back porch and front porch */
        delay(4000);  // TFTLCD_DELAY, 40,
        writeRegister16(0x10, 0x3420); /* set non-display area refresh cycle ISC[3:0] */
        writeRegister16(0x13, 0x3045); /* FMARK function */
        delay(7000);  // TFTLCD_DELAY, 70,
        writeRegister16(0x30, 0x0000); /* RGB interface setting */
        writeRegister16(0x31, 0x0402); /* Frame marker Position */
        writeRegister16(0x32, 0x0307); /* RGB interface polarity */
        writeRegister16(0x33, 0x0304); /* SAP, BT[3:0], AP, DSTB, SLP, STB */
        writeRegister16(0x34, 0x0004); /* DC1[2:0], DC0[2:0], VC[2:0] */
        writeRegister16(0x35, 0x0401); /* VREG1OUT voltage */
        writeRegister16(0x36, 0x0707); /* VDV[4:0] for VCOM amplitude */
        writeRegister16(0x37, 0x0305); /* SAP, BT[3:0], AP, DSTB, SLP, STB */
        writeRegister16(0x38, 0x0610); /* DC1[2:0], DC0[2:0], VC[2:0] */
        writeRegister16(0x39, 0x0610); /* VREG1OUT voltage */
        writeRegister16(0x01, 0x0100); /* VDV[4:0] for VCOM amplitude */
        writeRegister16(0x02, 0x0300); /* VCM[4:0] for VCOMH */
        switch(rotation)
        {
            default:
                writeRegister16(0x03, 0x1030); /* Entry Mode: ORG=0, ID=3, AM=0 */
                break;
            case 1:
                writeRegister16(0x03, 0x1028); /* Entry Mode: ORG=0, ID=2, AM=1 */
                break;
            case 2:
                writeRegister16(0x03, 0x1000); /* Entry Mode: ORG=0, ID=0, AM=0 */
                break;
            case 3:
                writeRegister16(0x03, 0x1018); /* Entry Mode: ORG=0, ID=1, AM=1 */
                break;
        }
        writeRegister16(0x08, 0x0808); /* GRAM Vertical Address */
        writeRegister16(0x0A, 0x0008);
        writeRegister16(0x60, 0x2700); /* Gate Scan Line */
        writeRegister16(0x61, 0x0001); /* NDL,VLE, REV */
        writeRegister16(0x90, 0x013E);
        writeRegister16(0x92, 0x0100);
        writeRegister16(0x93, 0x0100);
        writeRegister16(0xA0, 0x3000);
        writeRegister16(0xA3, 0x0010);
        writeRegister16(0x07, 0x0001);
        writeRegister16(0x07, 0x0021);
        writeRegister16(0x07, 0x0023);
        writeRegister16(0x07, 0x0033);
        writeRegister16(0x07, 0x0133);
    }
    else if(ControllerType == 0x7783)
    {
        writeRegister16(0x0001, 0x0100);
        writeRegister16(0x0002, 0x0700);
        switch(rotation)
        {
            default:
                writeRegister16(0x0003, 0x1030); /* Entry Mode: ID=3, AM=0 */
                break;
            case 1:
                writeRegister16(0x0003, 0x1028); /* Entry Mode: ID=2, AM=1 */
                break;
            case 2:
                writeRegister16(0x0003, 0x1000); /* Entry Mode: ID=0, AM=0 */
                break;
            case 3:
                writeRegister16(0x0003, 0x1018); /* Entry Mode: ID=1, AM=1 */
                break;
        }
        writeRegister16(0x0008, 0x0302);
        writeRegister16(0x0009, 0x0000);
        writeRegister16(0x000A, 0x0008);
        //*******POWER CONTROL REGISTER INITIAL*******//
        writeRegister16(0x0010, 0x0790);
        writeRegister16(0x0011, 0x0005);
        writeRegister16(0x0012, 0x0000);
        writeRegister16(0x0013, 0x0000);
        delay(200000); //delayms(50 );
        //********POWER SUPPPLY STARTUP 1 SETTING*******//
        writeRegister16(0x0010, 0x12B0);
        delay(200000); // delayms(50 );
        writeRegister16(0x0011, 0x0007);
        delay(200000); // delayms(50 );
        //********POWER SUPPLY STARTUP 2 SETTING******//
        writeRegister16(0x0012, 0x008C);
        writeRegister16(0x0013, 0x1700);
        writeRegister16(0x0029, 0x0022);
        delay(200000); // delayms(50 );
        //******GAMMA CLUSTER SETTING******//
        writeRegister16(0x0030, 0x0000);
        writeRegister16(0x0031, 0x0505);
        writeRegister16(0x0032, 0x0205);
        writeRegister16(0x0035, 0x0206);
        writeRegister16(0x0036, 0x0408);
        writeRegister16(0x0037, 0x0000);
        writeRegister16(0x0038, 0x0504);
        writeRegister16(0x0039, 0x0206);
        writeRegister16(0x003C, 0x0206);
        writeRegister16(0x003D, 0x0408);
        // -----------DISPLAY WINDOWS 240*320-------------//
        writeRegister16(0x0050, 0x0000);
        writeRegister16(0x0051, 0x00EF);
        writeRegister16(0x0052, 0x0000);
        writeRegister16(0x0053, 0x013F);
        //-----FRAME RATE SETTING-------//
        writeRegister16(0x0060, 0xA700);
        writeRegister16(0x0061, 0x0001);
        writeRegister16(0x0090, 0x0033); // RTNI setting
        //-------DISPLAY ON------//
        writeRegister16(0x0007, 0x0133);
    }
    else if(ControllerType == 0x8230)
    {
        // After pin Reset wait at least 100ms
        delay(200000);                   //At least 100ms
        writeRegister16(0x0046, 0x0002); // MTP Disable
        writeRegister16(0x0010, 0x1590);
        writeRegister16(0x0011, 0x0227);
        writeRegister16(0x0012, 0x80ff);
        writeRegister16(0x0013, 0x9c31);
        delay(200000);                   // At least 10ms
        writeRegister16(0x0002, 0x0300); // Set N-line = 1
        switch(rotation)
        {
            default:
                writeRegister16(0x0003, 0x1020); /* Entry Mode: ORG=0, ID=1, AM=1 */
                break;
            case 1:
                writeRegister16(0x0003, 0x1038); /* Entry Mode: ORG=0, ID=3, AM=0 */
                break;
            case 2:
                writeRegister16(0x0003, 0x1010); /* Entry Mode: ORG=0, ID=2, AM=1 */
                break;
            case 3:
                writeRegister16(0x0003, 0x1008); /* Entry Mode: ORG=0, ID=0, AM=0 */
                break;
        }
        writeRegister16(0x0060, 0xa700); // GS; gate scan: start position & drive line Q'ty
        writeRegister16(0x0061, 0x0001); // REV, NDL, VLE
        /*--------------------Gamma control------------------------*/
        writeRegister16(0x0030, 0x0303);
        writeRegister16(0x0031, 0x0303);
        writeRegister16(0x0032, 0x0303);
        writeRegister16(0x0033, 0x0300);
        writeRegister16(0x0034, 0x0003);
        writeRegister16(0x0035, 0x0303);
        writeRegister16(0x0036, 0x1400);
        writeRegister16(0x0037, 0x0303);
        writeRegister16(0x0038, 0x0303);
        writeRegister16(0x0039, 0x0303);
        writeRegister16(0x003a, 0x0300);
        writeRegister16(0x003b, 0x0003);
        writeRegister16(0x003c, 0x0303);
        writeRegister16(0x003d, 0x1400);
        //-----------------------------------------------------------//
        writeRegister16(0x0020, 0x0000); // GRAM horizontal address
        writeRegister16(0x0021, 0x0000); // GRAM vertical address
        //************** Partial Display control*********************//
        writeRegister16(0x0080, 0x0000);
        writeRegister16(0x0081, 0x0000);
        writeRegister16(0x0082, 0x0000);
        writeRegister16(0x0083, 0x0000);
        writeRegister16(0x0084, 0x0000);
        writeRegister16(0x0085, 0x0000);
        //-----------------------------------------------------------//
        writeRegister16(0x0092, 0x0200);
        writeRegister16(0x0093, 0x0303);
        writeRegister16(0x0090, 0x0010); // Set clocks/Line
        writeRegister16(0x0000, 0x0001);
        delay(200000);                   // Delay 200 ms
        writeRegister16(0x0007, 0x0173); // Display on setting
    }
    else
    {
        ControllerType = 0x9341;
        if(ControllerType == 0x9341)
        {
            writeCommand8(0x01);
            delay(1000000);      // Delay
            writeCommand8(0x29);
            delay(1000000);      // Delay
            writeCommand8(0x28); // ILI9341_DISP ON Display off

            writeCommand8(0xEF);
            writeData8(0x03);
            writeData8(0x80);
            writeData8(0x02);
            writeCommand8(0xCF);
            writeData8(0x00);
            writeData8(0xC1);
            writeData8(0x30);
            writeCommand8(0xED);
            writeData8(0x64);
            writeData8(0x03);
            writeData8(0x12);
            writeData8(0x81);
            writeCommand8(0xE8);
            writeData8(0x85);
            writeData8(0x00);
            writeData8(0x78);
            writeCommand8(0xCB);
            writeData8(0x39);
            writeData8(0x2C);
            writeData8(0x00);
            writeData8(0x34);
            writeData8(0x02);
            writeCommand8(0xF7);
            writeData8(0x20);
            writeCommand8(0xEA);
            writeData8(0x00);
            writeData8(0x00);
            writeCommand8(0xC0); // ILI9341_PWCTR1  Power control
            writeData8(0x23);    // VRH[5:0]
            writeCommand8(0xC1); // ILI9341_PWCTR2  Power control
            writeData8(0x10);    // SAP[2:0];BT[3:0]
            writeCommand8(0xC5); // ILI9341_VMCTR1  VCM control
            writeData8(0x3e);
            writeData8(0x28);
            writeCommand8(0xC7); // ILI9341_VMCTR2  VCM control2
            writeData8(0x86);
            writeCommand8(0x36); // ILI9341_MADCTL  Memory Access Control
            switch(rotation)
            {
                default:
                    writeData8(0x48); /* X-Mirror:         MY=0, MX=1, MV=0, ML=0, BGR=1, MH=0 */
                    break;
                case 1:
                    writeData8(0x28); /* X-Y Ex, X-Mirror: MY=0, MX=0, MV=1, ML=0, BGR=1, MH=0 */
                    break;
                case 2:
                    writeData8(0x88); /* X/Y-Mirror:       MY=1, MX=0, MV=0, ML=0, BGR=1, MH=0 */
                    break;
                case 3:
                    writeData8(0xE8); /* X/Y Ex, Y-Mirror: MY=1, MX=1, MV=1, ML=0, BGR=1, MH=0 */
                    break;
            }
            writeCommand8(0x3A); // ILI9341_PIXFMT
            writeData8(0x55);
            writeCommand8(0xB1); // ILI9341_FRMCTR1
            writeData8(0x00);
            writeData8(0x18);
            writeCommand8(0xB6); // ILI9341_DFUNCTR  Display Function Control
            writeData8(0x08);
            writeData8(0x82);
            writeData8(0x27);
            writeCommand8(0xF2); // 3Gamma Function Disable
            writeData8(0x00);
            writeCommand8(0x26); // ILI9341_GAMMASET  Gamma curve selected
            writeData8(0x01);
            writeCommand8(0xE0); // ILI9341_GMCTRP1  Set Gamma
            writeData8(0x0F);
            writeData8(0x31);
            writeData8(0x2B);
            writeData8(0x0C);
            writeData8(0x0E);
            writeData8(0x08);
            writeData8(0x4E);
            writeData8(0xF1);
            writeData8(0x37);
            writeData8(0x07);
            writeData8(0x10);
            writeData8(0x03);
            writeData8(0x0E);
            writeData8(0x09);
            writeData8(0x00);
            writeCommand8(0xE1); // ILI9341_GMCTRN1  Set Gamma
            writeData8(0x00);
            writeData8(0x0E);
            writeData8(0x14);
            writeData8(0x03);
            writeData8(0x11);
            writeData8(0x07);
            writeData8(0x31);
            writeData8(0xC1);
            writeData8(0x48);
            writeData8(0x08);
            writeData8(0x0F);
            writeData8(0x0C);
            writeData8(0x31);
            writeData8(0x36);
            writeData8(0x0F);
            writeCommand8(0x11); //  ILI9341_SLPOUT  Exit Sleep
            delay(1000000);      //  Wait for 60ms
            writeCommand8(0x29); //  ILI9341_DISPON  Display on
        }
    }
#ifdef RESISTIVETOUCH
    Cal_ResTouch();
#endif
    fillScreen(BLACK);
}


void setAddrWindow(int x1, int y1, int x2, int y2)
{
    int x, y, t;
    switch(ControllerType)
    {
        default:
        /*  (0, 0)   (239, 0)   */
        /*     +--------+       */
        /*     |x1,y1   |       */
        /*     |        |       */
        /*     |        |       */
        /*     |   x2,y2|       */
        /*     +--------+       */
        /*  (0, 319) (239, 319) */
            switch(rotation)
            {
                default:
                    x  = x1;
                    y  = y1;
                    break;
                case 1:
                    t  = y1;
                    y1 = x1;
                    x1 = TFTWIDTH - 1 - y2;
                    y2 = x2;
                    x2 = TFTWIDTH - 1 - t;
                    x  = x2;
                    y  = y1;
                    break;
                case 2:
                    t  = x1;
                    x1 = TFTWIDTH - 1 - x2;
                    x2 = TFTWIDTH - 1 - t;
                    t  = y1;
                    y1 = TFTHEIGHT - 1 - y2;
                    y2 = TFTHEIGHT - 1 - t;
                    x  = x2;
                    y  = y2;
                    break;
                case 3:
                    t  = x1;
                    x1 = y1;
                    y1 = TFTHEIGHT - 1 - x2;
                    x2 = y2;
                    y2 = TFTHEIGHT - 1 - t;
                    x  = x1;
                    y  = y2;
                    break;
            }
            writeRegister16(0x0050, x1); // Set address window
            writeRegister16(0x0051, x2);
            writeRegister16(0x0052, y1);
            writeRegister16(0x0053, y2);
            writeRegister16(0x0020, x ); // Set address counter to top left
            writeRegister16(0x0021, y );
            writeCommand16(0x0022);
            break;
        case 0x8230:
        /* (239, 0)   (0, 0)   */
        /*     +--------+      */
        /*     |   x1,y1|      */
        /*     |        |      */
        /*     |x2,y2   |      */
        /*     |        |      */
        /*     +--------+      */
        /* (239, 319) (0, 319) */
            switch(rotation)
            {
                default:
                    t  = x1;
                    x1 = TFTWIDTH - 1 - x2;
                    x2 = TFTWIDTH - 1 - t;
                    x  = x2;
                    y  = y1;
                    break;
                case 1:
                    t  = y1;
                    y1 = x1;
                    x1 = t;
                    t  = y2;
                    y2 = x2;
                    x2 = t;
                    x  = x1;
                    y  = y1;
                    break;
                case 2:
                    t  = y1;
                    y1 = TFTHEIGHT - 1 - y2;
                    y2 = TFTHEIGHT - 1 - t;
                    x  = x1;
                    y  = y2;
                    break;
                case 3:
                    t  = x1;
                    x1 = TFTWIDTH  - 1 - y2;
                    y2 = TFTHEIGHT - 1 - t;
                    t  = y1;
                    y1 = TFTHEIGHT - 1 - x2;
                    x2 = TFTWIDTH  - 1 - t;
                    x  = x2;
                    y  = y2;
                    break;
            }
            writeRegister16(0x0050, x1); // Set address window
            writeRegister16(0x0051, x2);
            writeRegister16(0x0052, y1);
            writeRegister16(0x0053, y2);
            writeRegister16(0x0020, x ); // Set address counter to top left
            writeRegister16(0x0021, y );
            writeCommand16(0x0022);
            break;
        case 0x9341:
            writeCommand8(0x2A);          // ILI9341_CASET Column addr set
            writeData8((uint8_t)(x1>>8));
            writeData8((uint8_t)x1);      // XSTART
            writeData8((uint8_t)(x2>>8));
            writeData8((uint8_t)x2);      // XEND
            writeCommand8(0x2B);          // ILI9341_PASET  Row addr set
            writeData8((uint8_t)(y1>>8));
            writeData8((uint8_t)y1);      // YSTART
            writeData8((uint8_t)(y2>>8));
            writeData8((uint8_t)y2);      // YEND
            writeCommand8(0x2C);          // ILI9341_RAMWR  write to RAM
            break;
    }
}

void flood(uint16_t color, uint32_t len)
{
    uint16_t blocks;
    uint8_t i, hi = color >> 8, lo = color;
    if((ControllerType == 0x4535) || (ControllerType == 0x7783))
    {
        CD_COMMAND;
        write8(0x00); // High byte of GRAM register...
        write8(0x22); // Write data to GRAM
    }

    // Write first pixel normally, decrement counter by 1
    CD_DATA;
    write8(hi);
    write8(lo);
    len--;
	
    blocks = (uint16_t)(len/64); // 64 pixels/block
    if(hi == lo)
    {
		// High and low bytes are identical. Leave prior data
		// on the port(s) and just toggle the write strobe.
		while(blocks--)
		{
		    i = 16; // 64 pixels/block / 4 pixels/pass
			do{
#ifndef SPI_LCD
				WR_STROBE; WR_STROBE; WR_STROBE; WR_STROBE; // 2 bytes/pixel
				WR_STROBE; WR_STROBE; WR_STROBE; WR_STROBE; // x 4 pixels
#endif
#ifdef SPI_LCD
				write8(hi); write8(lo); write8(hi); write8(lo);
				write8(hi); write8(lo); write8(hi); write8(lo);
#endif
			}while(--i);
		}
		// Fill any remaining pixels (1 to 64)
		for (i = (uint8_t)len & 63; i--; )
		{
#ifndef SPI_LCD
		  WR_STROBE;
		  WR_STROBE;
#endif
#ifdef SPI_LCD
		  write8(hi);
		  write8(lo);
#endif
		}
	}
    else
    {
        while(blocks--)
        {
            i = 16; // 64 pixels/block / 4 pixels/pass
            do{
                write8(hi); write8(lo); write8(hi); write8(lo);
                write8(hi); write8(lo); write8(hi); write8(lo);
			}while(--i);
		}
		for(i = (uint8_t)len & 63; i--;)
		{
			write8(hi);
			write8(lo);
		}
	}
	
//	CS_IDLE;
}

void drawFastHLine(int16_t x, int16_t y, int16_t length, uint16_t color) {
  
	int16_t x2;

	// Initial off-screen clipping
	if ((length <= 0) || (y < 0) || (y >= _height) || (x >= _width) || ((x2 = (x + length - 1)) < 0)) return;

	if (x < 0) {        // Clip left
		length += x;
		x       = 0;
	}

	if (x2 >= _width) { // Clip right
		x2      = _width - 1;
		length  = x2 - x + 1;
	}

	setAddrWindow(x, y, x2, y);
	flood(color, length);
	setAddrWindow(0, 0, _width - 1, _height - 1);
}

void drawFastVLine(int16_t x, int16_t y, int16_t length, uint16_t color) {
	int16_t y2;

	// Initial off-screen clipping
	if ((length <= 0 ) || (x < 0 ) || (x >= _width) || (y >= _height) || ((y2 = (y+length-1)) < 0)) return;
	
	if (y < 0) {         // Clip top
		length += y;
		y       = 0;
	}
	
	if (y2 >= _height) { // Clip bottom
		y2      = _height - 1;
		length  = y2 - y + 1;
	}

	setAddrWindow(x, y, x, y2);
	flood(color, length);
	setAddrWindow(0, 0, _width - 1, _height - 1);
}

void fillRect(int16_t x1, int16_t y1, int16_t w, int16_t h, uint16_t fillcolor) {
	
	int16_t  x2, y2;

	// Initial off-screen clipping
	if ( (w <= 0) || (h <= 0) || (x1 >= _width) || (y1 >= _height) || ((x2 = x1+w-1) < 0) || ((y2 = y1+h-1) < 0 )) return;
	
	if (x1 < 0) { // Clip left
		w += x1;
		x1 = 0;
	}
	
	if (y1 < 0) { // Clip top
		h += y1;
		y1 = 0;
	}
	
	if (x2 >= _width) { // Clip right
		x2 = _width - 1;
		w  = x2 - x1 + 1;
	}
	
	if (y2 >= _height) { // Clip bottom
		y2 = _height - 1;
		h  = y2 - y1 + 1;
	}

	setAddrWindow(x1, y1, x2, y2);
	flood(fillcolor, (uint32_t)w * (uint32_t)h);
	setAddrWindow(0, 0, _width - 1, _height - 1);
}

void fillScreen(uint16_t color)
{
  setAddrWindow( 0, 0, _width-1, _height-1 );
  flood(color, (long)TFTWIDTH * (long)TFTHEIGHT);
}

void drawPixel(int16_t x, int16_t y, uint16_t color)
{
  // Clip
  if ((x < 0) || (y < 0) || (x >= _width) || (y >= _height)) return;

  setAddrWindow( x, y, x, y );
  flood(color, 1);
}

// Pass 8-bit (each) R,G,B, get back 16-bit packed color
uint16_t color565(uint8_t r, uint8_t g, uint8_t b) {
	return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
void writeA16B3(uint16_t address, uint8_t ub, uint8_t mb, uint8_t lb){
	uint8_t hi , lo;
	
//	CS_ACTIVE;
	
	hi = (address) >> 8; lo = (address);
	CD_COMMAND;
	write8(hi);
	write8(lo);
	
	CD_DATA;
	
	write8(ub);
	write8(ub);
	write8(mb);
	write8(mb);
	write8(lb);
	write8(lb);
}

void drawLine3Byte(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint8_t r, uint8_t g, uint8_t b) {
 
	int16_t steep = abs(y1 - y0) > abs(x1 - x0);
	if (steep) {
		swap(x0, y0);
		swap(x1, y1);
	}

	if (x0 > x1) {
		swap(x0, x1);
		swap(y0, y1);
	}

	int16_t dx, dy;
	dx = x1 - x0;
	dy = abs(y1 - y0);

	int16_t err = dx / 2;
	int16_t ystep;

	if (y0 < y1) ystep = 1;
	else ystep = -1;

	for (; x0<=x1; x0++) {
		if (steep) drawPixel3(y0, x0, r, g, b);
		else drawPixel3(x0, y0, r, g, b);
		err -= dy;
		if (err < 0) {
			y0 += ystep;
			err += dx;
		}
	}
}

void drawPixel3(int16_t x, int16_t y, uint8_t r, uint8_t g, uint8_t b) {

	if ((x < 0) || (y < 0) || (x >= _width) || (y >= _height)) return;

//	CS_ACTIVE;

    writeRegister16(0x0020, x);
    writeRegister16(0x0021, y);
    writeA16B3(0x0022, r , g, b);
	
//	CS_IDLE;
}

void drawChar(int16_t x1, int16_t y1, char c, uint16_t fgcolor, uint16_t bgcolor, uint8_t size)
{
  int16_t x2, y2;
  int8_t bit, array, dot, sizebit, sizearray;

  x2 = x1 + ( 5 * ( int16_t)size ) - 1;
  y2 = y1 + ( 8 * ( int16_t)size ) - 1;
  setAddrWindow(x1, y1, x2, y2);
  for(bit=0; bit<8; bit++)
  {
    for(sizebit=0; sizebit<size; sizebit++)
    {
      for(array=0; array<5; array++)
      {
        for(sizearray=0; sizearray<size; sizearray++)
        {
          dot = ( font[(c*5)+array]>>(bit) ) & 0x01;
          if( dot )
          {
            flood(fgcolor, 1);
          }
          else
          {
            flood(bgcolor, 1);
          }
        }
      }
    }
  }
}

void drawString(int16_t x, int16_t y, char *c, uint16_t fgcolor, uint16_t bgcolor, uint8_t size)
{
  while (c[0] != 0)
  {
    drawChar(x, y, c[0], fgcolor, bgcolor, size);
    x += size*6;
    c++;
  }
}

void drawImage(uint16_t pos_x, uint16_t pos_y, uint16_t size_x, uint16_t size_y, const uint8_t * image)
{
  uint32_t array_num = 0;

  setAddrWindow( pos_x, pos_y, (pos_x+size_x-1), (pos_y+size_y-1) );
  for(pos_y=size_y; pos_y>0; pos_y--)
  {
    for(pos_x=size_x; pos_x>0; pos_x--)
    {
      writeData8(image[array_num++]);
      writeData8(image[array_num++]);
    }
  }
}

void fillImage(const uint8_t * image)
{
  drawImage(0, 0, _width, _height, image);
}

void send_pixel(uint16_t pixel, const uint8_t * image)
{
  int n;
  int org_address = 0;
  
  for(n=0; n<pixel; n++)
  {
    writeData8(image[org_address++]);
    writeData8(image[org_address++]);
  }
}

void drawCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color)
{
  int16_t f = 1 - r;
  int16_t ddF_x = 1;
  int16_t ddF_y = -2 * r;
  int16_t x = 0;
  int16_t y = r;

  drawPixel(x0  , y0+r, color);
  drawPixel(x0  , y0-r, color);
  drawPixel(x0+r, y0  , color);
  drawPixel(x0-r, y0  , color);

  while (x<y) {
    if (f >= 0) {
      y--;
      ddF_y += 2;
      f += ddF_y;
    }
    x++;
    ddF_x += 2;
    f += ddF_x;
  
    drawPixel(x0 + x, y0 + y, color);
    drawPixel(x0 - x, y0 + y, color);
    drawPixel(x0 + x, y0 - y, color);
    drawPixel(x0 - x, y0 - y, color);
    drawPixel(x0 + y, y0 + x, color);
    drawPixel(x0 - y, y0 + x, color);
    drawPixel(x0 + y, y0 - x, color);
    drawPixel(x0 - y, y0 - x, color);
  }
}

void drawCircleHelper( int16_t x0, int16_t y0, int16_t r, uint8_t cornername, uint16_t color)
{
  int16_t f     = 1 - r;
  int16_t ddF_x = 1;
  int16_t ddF_y = -2 * r;
  int16_t x     = 0;
  int16_t y     = r;

  while (x<y) {
    if (f >= 0) {
      y--;
      ddF_y += 2;
      f     += ddF_y;
    }
    x++;
    ddF_x += 2;
    f     += ddF_x;
    if (cornername & 0x4) {
      drawPixel(x0 + x, y0 + y, color);
      drawPixel(x0 + y, y0 + x, color);
    } 
    if (cornername & 0x2) {
      drawPixel(x0 + x, y0 - y, color);
      drawPixel(x0 + y, y0 - x, color);
    }
    if (cornername & 0x8) {
      drawPixel(x0 - y, y0 + x, color);
      drawPixel(x0 - x, y0 + y, color);
    }
    if (cornername & 0x1) {
      drawPixel(x0 - y, y0 - x, color);
      drawPixel(x0 - x, y0 - y, color);
    }
  }
}

void fillCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color)
{
  drawFastVLine(x0, y0-r, 2*r+1, color);
  fillCircleHelper(x0, y0, r, 3, 0, color);
}

void fillCircleHelper(int16_t x0, int16_t y0, int16_t r, uint8_t cornername, int16_t delta, uint16_t color)
{
  int16_t f     = 1 - r;
  int16_t ddF_x = 1;
  int16_t ddF_y = -2 * r;
  int16_t x     = 0;
  int16_t y     = r;

  while (x<y) {
    if (f >= 0) {
      y--;
      ddF_y += 2;
      f     += ddF_y;
    }
    x++;
    ddF_x += 2;
    f     += ddF_x;

    if (cornername & 0x1) {
      drawFastVLine(x0+x, y0-y, 2*y+1+delta, color);
      drawFastVLine(x0+y, y0-x, 2*x+1+delta, color);
    }
    if (cornername & 0x2) {
      drawFastVLine(x0-x, y0-y, 2*y+1+delta, color);
      drawFastVLine(x0-y, y0-x, 2*x+1+delta, color);
    }
  }
}

// Bresenham's algorithm - thx wikpedia
void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color)
{
  int16_t steep = abs(y1 - y0) > abs(x1 - x0);
  if (steep) {
    swap(x0, y0);
    swap(x1, y1);
  }

  if (x0 > x1) {
    swap(x0, x1);
    swap(y0, y1);
  }

  int16_t dx, dy;
  dx = x1 - x0;
  dy = abs(y1 - y0);

  int16_t err = dx / 2;
  int16_t ystep;

  if (y0 < y1) {
    ystep = 1;
  } else {
    ystep = -1;
  }

  for (; x0<=x1; x0++) {
    if (steep) {
      drawPixel(y0, x0, color);
    } else {
      drawPixel(x0, y0, color);
    }
    err -= dy;
    if (err < 0) {
      y0 += ystep;
      err += dx;
    }
  }
}

void drawRoundRect(int16_t x, int16_t y, int16_t w, int16_t h, int16_t r, uint16_t color)
{
  // smarter version
  drawFastHLine(x+r  , y    , w-2*r, color); // Top
  drawFastHLine(x+r  , y+h-1, w-2*r, color); // Bottom
  drawFastVLine(x    , y+r  , h-2*r, color); // Left
  drawFastVLine(x+w-1, y+r  , h-2*r, color); // Right
  // draw four corners
  drawCircleHelper(x+r    , y+r    , r, 1, color);
  drawCircleHelper(x+w-r-1, y+r    , r, 2, color);
  drawCircleHelper(x+w-r-1, y+h-r-1, r, 4, color);
  drawCircleHelper(x+r    , y+h-r-1, r, 8, color);
}

// Fill a rounded rectangle
void fillRoundRect(int16_t x, int16_t y, int16_t w, int16_t h, int16_t r, uint16_t color)
{
  // smarter version
  fillRect(x+r, y, w-2*r, h, color);

  // draw four corners
  fillCircleHelper(x+w-r-1, y+r, r, 1, h-2*r-1, color);
  fillCircleHelper(x+r    , y+r, r, 2, h-2*r-1, color);
}

// Draw a triangle
void drawTriangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint16_t color)
{
  drawLine(x0, y0, x1, y1, color);
  drawLine(x1, y1, x2, y2, color);
  drawLine(x2, y2, x0, y0, color);
}

// Fill a triangle
void fillTriangle ( int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint16_t color)
{
  int16_t a, b, y, last;

  // Sort coordinates by Y order (y2 >= y1 >= y0)
  if (y0 > y1) {
    swap(y0, y1); swap(x0, x1);
  }
  if (y1 > y2) {
    swap(y2, y1); swap(x2, x1);
  }
  if (y0 > y1) {
    swap(y0, y1); swap(x0, x1);
  }

  if(y0 == y2) { // Handle awkward all-on-same-line case as its own thing
    a = b = x0;
    if(x1 < a)      a = x1;
    else if(x1 > b) b = x1;
    if(x2 < a)      a = x2;
    else if(x2 > b) b = x2;
    drawFastHLine(a, y0, b-a+1, color);
    return;
  }

  int16_t
    dx01 = x1 - x0,
    dy01 = y1 - y0,
    dx02 = x2 - x0,
    dy02 = y2 - y0,
    dx12 = x2 - x1,
    dy12 = y2 - y1,
    sa   = 0,
    sb   = 0;

  // For upper part of triangle, find scanline crossings for segments
  // 0-1 and 0-2.  If y1=y2 (flat-bottomed triangle), the scanline y1
  // is included here (and second loop will be skipped, avoiding a /0
  // error there), otherwise scanline y1 is skipped here and handled
  // in the second loop...which also avoids a /0 error here if y0=y1
  // (flat-topped triangle).
  if(y1 == y2) last = y1;   // Include y1 scanline
  else         last = y1-1; // Skip it

  for(y=y0; y<=last; y++) {
    a   = x0 + sa / dy01;
    b   = x0 + sb / dy02;
    sa += dx01;
    sb += dx02;
    /* longhand:
    a = x0 + (x1 - x0) * (y - y0) / (y1 - y0);
    b = x0 + (x2 - x0) * (y - y0) / (y2 - y0);
    */
    if(a > b) swap(a,b);
    drawFastHLine(a, y, b-a+1, color);
  }

  // For lower part of triangle, find scanline crossings for segments
  // 0-2 and 1-2.  This loop is skipped if y1=y2.
  sa = dx12 * (y - y1);
  sb = dx02 * (y - y0);
  for(; y<=y2; y++) {
    a   = x1 + sa / dy12;
    b   = x0 + sb / dy02;
    sa += dx12;
    sb += dx02;
    /* longhand:
    a = x1 + (x2 - x1) * (y - y1) / (y2 - y1);
    b = x0 + (x2 - x0) * (y - y0) / (y2 - y0);
    */
    if(a > b) swap(a,b);
    drawFastHLine(a, y, b-a+1, color);
  }
}


void displayOff(void)
{
    switch(ControllerType)
    {
        case 0x9341: // ILI9341
            writeCommand8(0x28); // Display off
            delay(100000);
            writeCommand8(0x10); // Sleep in
            break;
        case 0x8230: // Himax HX8230-like
            writeRegister16(0x07, 0x0000); // Display off
            writeRegister16(0x10, 0x0000); // Sleep in
            break;
        default: // ILI9341
            writeCommand8(0x28);
            delay(100000);
            writeCommand8(0x10);
            break;
    }
}


void displayOn(void)
{
    switch(ControllerType)
    {
        case 0x9341: // ILI9341
            writeCommand8(0x11); // Sleep out
            delay(1000000);
            writeCommand8(0x29); // Display on
            break;
        case 0x8230: // Himax HX8230-like
            writeRegister16(0x10, 0x1490);
            delay(5000);
            writeRegister16(0x07, 0x0133); // Display on
            break;
        default:
            writeCommand8(0x11);
            delay(1000000);
            writeCommand8(0x29);
            break;
    }
}


/*****************************************************************************/
#ifdef RESISTIVETOUCH
// Resistive Touch
//          YP(YU)
//        +--------+
//        |        |
//        |        |
// XP(XL) |        | XM(XR)
//        |        |
//        |        |
//        +--------+
//          YM(YD)

static void ResTouch_Active(void)
{
  // XP: Hi-Z
  // XM: Hi-Z
  // YP: Hi-Z
  // YM: Hi-Z
  LCD_nCS_to_1;  // LCD Disable
  TOUCH_XP &= ~PORT_PCR_MUX_MASK;  /* MUX=0: Disable (Hi-Z) XP */
  TOUCH_XM &= ~PORT_PCR_MUX_MASK;  /* MUX=0: Disable (Hi-Z) XM */
  TOUCH_YP &= ~PORT_PCR_MUX_MASK;  /* MUX=0: Disable (Hi-Z) YP */
  TOUCH_YM &= ~PORT_PCR_MUX_MASK;  /* MUX=0: Disable (Hi-Z) YM */
}

static void ResTouch_Inactive(void)
{
  // XP: Output High
  // XM: Output High
  // YP: Output High
  // YM: Output High
  TOUCH_XP_to_1;               /* Output high on XP */
  TOUCH_XP = PORT_PCR_MUX(1);  /* MUX=1: Select GPIO on XP */
  TOUCH_XP_to_out;             /* Pin is configured as general-purpose output */
  TOUCH_XM_to_1;               /* Output high on XM */
  TOUCH_XM = PORT_PCR_MUX(1);  /* MUX=1: Select GPIO */
  TOUCH_YP_to_1;               /* Output high on YP */
  TOUCH_YP = PORT_PCR_MUX(1);  /* MUX=1: Select GPIO on YP */
  TOUCH_YM_to_1;               /* Output high on YM */
  TOUCH_YM = PORT_PCR_MUX(1);  /* MUX=1: Select GPIO on YM */
  LCD_nCS_to_0; // LCD Enable
}

static uint16_t ResTouch_IsTouch(void)
{
  uint32_t dummy;

  // XM: Hi-Z (Observe)
  // XP: Input with Pullup
  // YP: Hi-Z
  // YM: Strong Drive (Low)
  TOUCH_XM &= ~PORT_PCR_MUX_MASK;  /* MUX=0: Disable (Hi-Z) XM */
  TOUCH_XP |= PORT_PCR_MUX(1)  |   /* MUX=1: Select GPIO on XP */
              PORT_PCR_PE_MASK |   /* PE=1: Internal pullup or pulldown resistor is enabled */
              PORT_PCR_PS_MASK;    /* PS=1: Internal pullup resistor is enabled */
  TOUCH_XP_to_in;                  /* PDD[10]=0: XP is configured as general-purpose input */
  TOUCH_YM_to_0;                   /* Output low on YM */
  TOUCH_YM = PORT_PCR_MUX(1);      /* MUX=1: Select GPIO YM */
  RUN_ADC_ON_XM;                   /* Dummy Strat conversion for XM */
  while( !(ADC_FOR_XM->SC1[0] & ADC_SC1_COCO_MASK) );  /* Wait conversion to complete */
  dummy = ADC_FOR_XM->R[0];        /* Dummy read for ADC result */
  RUN_ADC_ON_XM;                   /* Strat conversion for XM */
  while( !(ADC_FOR_XM->SC1[0] & ADC_SC1_COCO_MASK) );  /* Wait conversion to complete */
  TOUCH_XP_to_out;                 /* Pin is configured as general-purpose output */
  TOUCH_XP &= ~PORT_PCR_MUX_MASK;  /* MUX=0: Disable (Hi-Z) XP */
  TOUCH_XP &= ~PORT_PCR_PE_MASK;   /* PE=0: Internal pull is disabled on XP */
  TOUCH_YM &= ~PORT_PCR_MUX_MASK;  /* MUX=0: Disable (Hi-Z) YM */
  return( ADC_FOR_XM->R[0] < 0x700 );    /* Return '1' if anywhre on Touch Panel was pressed */
}

static uint16_t ResTouch_GetX(void)
{
  uint32_t dummy;

  // XP: Strong Drive (High)
  // XM: Strong Drive (Low)
  // YP: Hi-Z (observe)
  // YM: Hi-Z
  TOUCH_XP_to_1;                   /* Output high on XP */
  TOUCH_XP = PORT_PCR_MUX(1);      /* MUX=1: Select GPIO on XP */
  TOUCH_XM_to_0;                   /* Output low on XM */
  TOUCH_XM = PORT_PCR_MUX(1);      /* MUX=1: Select GPIO on XM */
  TOUCH_YP &= ~PORT_PCR_MUX_MASK;  /* MUX=0: Disable (Hi-Z) YP */
  TOUCH_YM &= ~PORT_PCR_MUX_MASK;  /* MUX=0: Disable (Hi-Z) YM */
  RUN_ADC_ON_YP;                   /* Dummy Strat conversion on YP */
  while( !(ADC_FOR_YP->SC1[0] & ADC_SC1_COCO_MASK) );  /* Wait conversion to complete */
  dummy = ADC_FOR_YP->R[0];
  RUN_ADC_ON_YP;                   /* Strat conversion on YP */
  while( !(ADC_FOR_YP->SC1[0] & ADC_SC1_COCO_MASK) );  /* Wait conversion to complete */
  TOUCH_XP &= ~PORT_PCR_MUX_MASK;  /* MUX=0: Disable */
  TOUCH_XM &= ~PORT_PCR_MUX_MASK;  /* MUX=0: Disable */
  TOUCH_YP &= ~PORT_PCR_MUX_MASK;  /* MUX=0: Disable */
  TOUCH_YM &= ~PORT_PCR_MUX_MASK;  /* MUX=0: Disable */
  return( ADC_FOR_YP->R[0] );
}

static uint16_t ResTouch_GetY(void)
{
  uint32_t dummy;

  // XP: Hi-Z
  // XM: Hi-Z (Observe)
  // YP: Strong Drive (High)
  // YM: Strong Drive (Low)
  TOUCH_YP_to_1;               /* Output high on YP */
  TOUCH_YP = PORT_PCR_MUX(1);  /* MUX=1: Select GPIO on YP */
  TOUCH_YM_to_0;               /* Output low on YM */
  TOUCH_YM = PORT_PCR_MUX(1);  /* MUX=1: Select GPIO on YM */
  RUN_ADC_ON_XM;               /* Dummy Strat conversion for XM */
  while( !(ADC_FOR_XM->SC1[0] & ADC_SC1_COCO_MASK) );  /* Wait conversion to complete */
  dummy = ADC_FOR_XM->R[0];
  RUN_ADC_ON_XM;               /* Strat conversion for XM */
  while( !(ADC_FOR_XM->SC1[0] & ADC_SC1_COCO_MASK) );  /* Wait conversion to complete */
  TOUCH_XP &= ~PORT_PCR_MUX_MASK;  /* MUX=0: Disable */
  TOUCH_XM &= ~PORT_PCR_MUX_MASK;  /* MUX=0: Disable */
  TOUCH_YP &= ~PORT_PCR_MUX_MASK;  /* MUX=0: Disable */
  TOUCH_YM &= ~PORT_PCR_MUX_MASK;  /* MUX=0: Disable */
  return( ADC_FOR_XM->R[0] );
}

// return value - 1: touch, 0: not touch
uint8_t ResTouch_GetXY(uint16_t *x, uint16_t *y)
{
  uint8_t ret = 0;
  static uint16_t adcx, adcy;
  static uint32_t xx, yy, buf;

  asm("CPSID   I");   /* Mask interrupts */
  ResTouch_Active();
  if( ResTouch_IsTouch() )
  {
    adcx = ResTouch_GetX();
    adcy = ResTouch_GetY();
    if( adcx < ResCalAveMinX ) adcx = ResCalAveMinX;
    if( adcx > ResCalAveMaxX ) adcx = ResCalAveMaxX;
    if( adcy < ResCalAveMinY ) adcy = ResCalAveMinY;
    if( adcy > ResCalAveMaxY ) adcy = ResCalAveMaxY;
    xx = ( 1000 * ( ( (uint32_t)adcx ) - ResCalAveMinX ) ) / ResSlopeX;
    yy = ( 1000 * ( ( (uint32_t)adcy ) - ResCalAveMinY ) ) / ResSlopeY;
    if(ControllerType == 0x9325) yy = TFTHEIGHT - yy;
#ifdef RESISTIVETOUCH_INV_X
    xx = TFTWIDTH - xx;
#endif
    switch(rotation)
    {
#ifdef KUMAN_K60
      default:
        yy = _height - yy;
        break;
      case 1:
        buf = xx;
        xx = _width - yy;
        yy = _height - buf;
        break;
      case 2:
        xx = _width - xx;
        break;
      case 3:
        buf = xx;
        xx = yy;
        yy = buf;
        break;
#else
      default:
        xx = _width - xx;
        break;
      case 1:
        buf = xx;
        xx = yy;
        yy = buf;
        break;
      case 2:
        yy = _height - yy;
        break;
      case 3:
        buf = xx;
        xx = _width - yy;
        yy = _height - buf;
        break;
#endif
    }
    *x = ( uint16_t)xx;
    *y = ( uint16_t)yy;
    ret = 1;
  }
  ResTouch_Inactive();
  asm("CPSIE   I");  /* Unmask interrupts */
  return( ret );
}

void Cal_ResTouch(void)
{
  uint8_t i, j;
  static uint32_t ResCalX[4], ResCalY[4], ResBuf;
  char Coords[20];

  if( (FLEXRAM->RAMn[0] == 0xFFFFFFFF) && (FLEXRAM->RAMn[1] == 0xFFFFFFFF) )
  {
    fillScreen(BLACK);

  /* Get Resistance for upper left corner */
  drawString( 10, 10, "Touch Here", WHITE, BLACK, 2 );
  fillRect( 0, 0, 5, 5, WHITE );
  ResTouch_Active();
    while( ResTouch_IsTouch() == 0 ) {}
    ResCalX[0] = ResTouch_GetX();
    ResCalY[0] = ResTouch_GetY();
  ResTouch_Inactive();
  sprintf( Coords, "%d x %d", ResCalX[0], ResCalY[0] );
  drawString( 100, 120, Coords, WHITE, BLACK, 2);
  fillScreen(BLACK);

  /* Get Resistance for lower left corner */
  drawString( 10, _height-20, "Touch Here", WHITE, BLACK, 2 );
  fillRect( 0, _height-5, 5, 5, WHITE );
  ResTouch_Active();
    while( ResTouch_IsTouch() == 0 ) {}
    ResCalX[1] = ResTouch_GetX();
    ResCalY[1] = ResTouch_GetY();
  ResTouch_Inactive();
  sprintf( Coords, "%d x %d", ResCalX[1], ResCalY[1] );
  drawString( 100, 120, Coords, WHITE, BLACK, 2);
  fillScreen(BLACK);

  /* Get Resistance for lower right corner */
  drawString( _width-(10*6*2)-10, _height-20, "Touch Here", WHITE, BLACK, 2 );
  fillRect( _width-5, _height-5, 5, 5, WHITE );
  ResTouch_Active();
    while( ResTouch_IsTouch() == 0 ) {}
    ResCalX[2] = ResTouch_GetX();
    ResCalY[2] = ResTouch_GetY();
  ResTouch_Inactive();
  sprintf( Coords, "%d x %d", ResCalX[2], ResCalY[2] );
  drawString( 100, 120, Coords, WHITE, BLACK, 2);
  fillScreen(BLACK);

    /* Get Resistance for upper right corner */
  drawString( _width-(10*6*2)-10, 10, "Touch Here", WHITE, BLACK, 2 );
  fillRect( _width-5, 0, 5, 5, WHITE );
  ResTouch_Active();
    while( ResTouch_IsTouch() == 0 ) {}
    ResCalX[3] = ResTouch_GetX();
    ResCalY[3] = ResTouch_GetY();
  ResTouch_Inactive();
  sprintf( Coords, "%d x %d", ResCalX[3], ResCalY[3] );
  drawString( 100, 120, Coords, WHITE, BLACK, 2);
  fillScreen(BLACK);

  for (i=0; i<4; ++i) {
    for (j=i+1; j<4; ++j) {
      if (ResCalX[i] > ResCalX[j]) {
        ResBuf =  ResCalX[i];
        ResCalX[i] = ResCalX[j];
        ResCalX[j] = ResBuf;
      }
    }
  }

  for (i=0; i<4; ++i) {
    for (j=i+1; j<4; ++j) {
      if (ResCalY[i] > ResCalY[j]) {
        ResBuf =  ResCalY[i];
        ResCalY[i] = ResCalY[j];
        ResCalY[j] = ResBuf;
      }
    }
  }

    ResCalAveMinX = (ResCalX[0] + ResCalX[1]) / 2;
    ResCalAveMaxX = (ResCalX[2] + ResCalX[3]) / 2;
    ResCalAveMinY = (ResCalY[0] + ResCalY[1]) / 2;
    ResCalAveMaxY = (ResCalY[2] + ResCalY[3]) / 2;
    ResSlopeX = ( 1000 * (ResCalAveMaxX - ResCalAveMinX) ) / 240;
    ResSlopeY = ( 1000 * (ResCalAveMaxY - ResCalAveMinY) ) / 320;

    while((FTFC->FSTAT & FTFC_FSTAT_CCIF_MASK) != FTFC_FSTAT_CCIF_MASK) {} /* Wait until any ongoing flash operation is completed */
    FLEXRAM->RAMn[0] = ResCalAveMinX;
    while((FTFC->FSTAT & FTFC_FSTAT_CCIF_MASK) != FTFC_FSTAT_CCIF_MASK) {} /* Wait until any ongoing flash operation is completed */
    FLEXRAM->RAMn[1] = ResCalAveMaxX;
    while((FTFC->FSTAT & FTFC_FSTAT_CCIF_MASK) != FTFC_FSTAT_CCIF_MASK) {} /* Wait until any ongoing flash operation is completed */
    FLEXRAM->RAMn[2] = ResCalAveMinY;
    while((FTFC->FSTAT & FTFC_FSTAT_CCIF_MASK) != FTFC_FSTAT_CCIF_MASK) {} /* Wait until any ongoing flash operation is completed */
    FLEXRAM->RAMn[3] = ResCalAveMaxY;
    while((FTFC->FSTAT & FTFC_FSTAT_CCIF_MASK) != FTFC_FSTAT_CCIF_MASK) {} /* Wait until any ongoing flash operation is completed */
    FLEXRAM->RAMn[4] = ResSlopeX;
    while((FTFC->FSTAT & FTFC_FSTAT_CCIF_MASK) != FTFC_FSTAT_CCIF_MASK) {} /* Wait until any ongoing flash operation is completed */
    FLEXRAM->RAMn[5] = ResSlopeY;
    while((FTFC->FSTAT & FTFC_FSTAT_CCIF_MASK) != FTFC_FSTAT_CCIF_MASK) {} /* Wait until any ongoing flash operation is completed */
  }
  else
  {
    ResCalAveMinX = FLEXRAM->RAMn[0];
    ResCalAveMaxX = FLEXRAM->RAMn[1];
    ResCalAveMinY = FLEXRAM->RAMn[2];
    ResCalAveMaxY = FLEXRAM->RAMn[3];
    ResSlopeX = FLEXRAM->RAMn[4];
    ResSlopeY = FLEXRAM->RAMn[5];
  }
}
#endif
