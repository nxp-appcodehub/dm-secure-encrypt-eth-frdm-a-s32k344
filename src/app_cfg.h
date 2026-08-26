/*==================================================================================================
*   Project              : RTD AUTOSAR 4.9
*   Platform             : CORTEXM
*   Peripheral           : HSE
*   Dependencies         : none
*
*   Autosar Version      : 4.9.0
*   Autosar Revision     : ASR_REL_4_9_REV_0000
*   Autosar Conf.Variant :
*   SW Version           : 7.0.1
*   Build Version        : S32K3_RTD_7_0_1_D2602_ASR_REL_4_9_REV_0000_20260206
*
*   Copyright 2020 - 2026 NXP
*
*   NXP Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms.  By expressly
*   accepting such terms or by downloading, installing, activating and/or otherwise
*   using the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms.  If you do not agree to be
*   bound by the applicable license terms, then you may not retain, install,
*   activate or otherwise use the software.
==================================================================================================*/

#ifndef APP_CFG_H_
#define APP_CFG_H_

/* Macro for NODE selection: Select TX_BOARD, RX_BOARD or INTRUDER_BOARD and
 * flash its corresponding profile */
#define TX_BOARD            (1u) /* TX_BOARD is selected */
#define RX_BOARD            (0u)
#define INTRUDER_BOARD      (0u)


/* Macro for BUTTON selection: Select INTERNAL_BUTTONS or EXTERNAL_BUTTONS and
 * flash its corresponding profile.*/
#define INTERNAL_BUTTONS    (1u) // SW2   = Encryption, SW3   = Transmission
#define EXTERNAL_BUTTONS    (0u) // PTE24 = Encryption, PTE25 = Transmission


#endif /* APP_CFG_H_ */
