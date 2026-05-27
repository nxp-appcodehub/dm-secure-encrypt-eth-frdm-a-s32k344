/*==================================================================================================
*   Project              : RTD AUTOSAR 4.9
*   Platform             : CORTEXM
*   Peripheral           : HSE
*   Dependencies         : none
*
*   Autosar Version      : 4.9.0
*   Autosar Revision     : ASR_REL_4_9_REV_0000
*   Autosar Conf.Variant :
*   SW Version           : 7.0.0
*   Build Version        : S32K3_RTD_7_0_0_D2512_ASR_REL_4_9_REV_0000_20251212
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

/**
*   @file
*
*   @addtogroup main_module main module documentation
*   @{
*/

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "OsIf.h"
#include "Pit_Ip.h"
#include "Hse_Ip.h"
#include "Gmac_Ip.h"
#include "Clock_Ip.h"
#include "IntCtrl_Ip.h"
#include "Siul2_Dio_Ip.h"
#include "Siul2_Port_Ip.h"

#include "S32K344.h"
#include "S32K344_SCB.h"
#include "S32K344_FLASH.h"
#include "S32K344_PFLASH.h"
#include "S32K344_LPSPI.h"

#include "Crypto_43_HSE.h"

#include "bitmap.h"
#include "lcd_func.h"
#include "app_cfg.h"

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
/* Function-like macros to set and get the status of the example run */
#define App_SetSuccessStatus(value)         (u32NumFailedOperations += ((value) ? 0u : 1u))
#define App_GetSuccessStatus()              (0u == u32NumFailedOperations)

/* Identifier of the KeyElement that contains the key material */
#define KEY_MATERIAL_ELEMENT_ID_U32         ((uint32)1u)

/* Take the generated value of the Crypto Driver Object Id used for symmetric primitives */
#define APP_SYMMETRIC_CDO_ID                (CryptoConf_CryptoDriverObject_CDO_HSE_Symmetric)

/* ----------------------------------------------------------------------------------------------- */
/*    LOCAL MACROS related to the 'AES128 encrypt/decrypt' part of the example                     */
/* ----------------------------------------------------------------------------------------------- */
/* Take the generated value of the AES128 Encrypt/Decrypt key id from the configuration file */
#define APP_AES128_KEY_ID                   (CryptoConf_CryptoKey_Crypto_Key_HSE_AES128)
/* Size in bytes of the AES128 Encrypt/Decrypt key */
#define APP_AES128_KEY_SIZE                 (16u)
/* Size in bytes of the buffer where the Crypto driver will place the result of the encrypt/decrypt operations
   In this sample app, should be large enough to fit encryption/decryption of a 16 byte and respectively 64 bytes blocks of data */
#define APP_AES128_ECB_RESULT_SIZE          (64u)

/* ----------------------------------------------------------------------------------------------- */
/*    LOCAL MACROS related to the 'Application' part of the example                                */
/* ----------------------------------------------------------------------------------------------- */
#define HTONL(a32)                          __builtin_bswap32(a32)
#define NTOHL(a32)                          __builtin_bswap32(a32)
#define HTONS(a16)                          __builtin_bswap16(a16)
#define NTOHS(a16)                          __builtin_bswap16(a16)

#define HEADER_SIZE                         (14u)
#define ETHERTYPE                           (0x8888u)
#define PAYLOAD_SIZE                        (1024u)
#define FCS_SIZE                            (4u)
#define FRAME_SIZE                          (HEADER_SIZE + PAYLOAD_SIZE + FCS_SIZE)



/*==================================================================================================
*                                      LOCAL CONSTANTS
===================================================================================================*/
/* ----------------------------------------------------------------------------------------------- */
/*    LOCAL CONSTANTS related to the 'AES128 encrypt/decrypt' part of the example                  */
/* ----------------------------------------------------------------------------------------------- */
/* ---- Crypto job sub-structures for AES 128 ECB Encrypt ---------------------------------------- */
static const Crypto_PrimitiveInfoType App_Aes128EcbEncryptPrimitiveInfo =
{
    CRYPTO_ENCRYPT,                     /* service                     - Contains the enum of the used service, e.g. Encrypt */
    {
        CRYPTO_ALGOFAM_AES,             /* family                      - The family of the algorithm */
        CRYPTO_ALGOFAM_NOT_SET,         /* secondaryFamily             - The secondary family of the algorithm  */
        APP_AES128_KEY_SIZE,            /* keyLength                   - The key length in bits to be used with that algorithm */
        CRYPTO_ALGOMODE_ECB             /* mode                        - The operation mode to be used with that algorithm */
    }
};

/* ---- Crypto job sub-structures for AES 128 ECB Decrypt ---------------------------------------- */
static const Crypto_PrimitiveInfoType App_Aes128EcbDecryptPrimitiveInfo =
{
    CRYPTO_DECRYPT,                     /* service                     - Contains the enum of the used service, e.g. Encrypt */
    {
        CRYPTO_ALGOFAM_AES,             /* family                      - The family of the algorithm */
        CRYPTO_ALGOFAM_NOT_SET,         /* secondaryFamily             - The secondary family of the algorithm  */
        APP_AES128_KEY_SIZE,            /* keyLength                   - The key length in bits to be used with that algorithm */
        CRYPTO_ALGOMODE_ECB             /* mode                        - The operation mode to be used with that algorithm */
    }
};



/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/
/* Variable storing the number of failed operations in the example */
static uint32 u32NumFailedOperations = 0U;

/* ----------------------------------------------------------------------------------------------- */
/*    LOCAL VARIABLES related to the 'AES128 encrypt/decrypt' part of the example                  */
/* ----------------------------------------------------------------------------------------------- */
/* --- The following RAM variables need to be put in non-cacheable memory in order to be correctly seen by HSE --- */
#define CRYPTO_43_HSE_START_SEC_VAR_INIT_8_NO_CACHEABLE
#include "Crypto_43_HSE_MemMap.h"

static uint8 App_au8Aes128EcbKey_1[APP_AES128_KEY_SIZE] __attribute__((aligned)) =
{
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f
};

#define CRYPTO_43_HSE_STOP_SEC_VAR_INIT_8_NO_CACHEABLE
#include "Crypto_43_HSE_MemMap.h"


#define CRYPTO_43_HSE_START_SEC_VAR_CLEARED_8_NO_CACHEABLE
#include "Crypto_43_HSE_MemMap.h"

static uint8  App_au8Aes128EcbResult[APP_AES128_ECB_RESULT_SIZE];

#define CRYPTO_43_HSE_STOP_SEC_VAR_CLEARED_8_NO_CACHEABLE
#include "Crypto_43_HSE_MemMap.h"


#define CRYPTO_43_HSE_START_SEC_VAR_CLEARED_32_NO_CACHEABLE
#include "Crypto_43_HSE_MemMap.h"

static uint32 App_u32Aes128EcbResultSize;

#define CRYPTO_43_HSE_STOP_SEC_VAR_CLEARED_32_NO_CACHEABLE
#include "Crypto_43_HSE_MemMap.h"

/* ---- Crypto job sub-structures for AES 128 ECB Encrypt ---------------------------------------- */
static Crypto_JobPrimitiveInfoType App_JobAes128EcbEncryptPrimitiveInfo =
{
    0U,                                  /* callbackId                 - Identifier of the callback function, to be called, if the configured service finished. */
    &App_Aes128EcbEncryptPrimitiveInfo,  /* primitiveInfo              - Pointer to a structure containing further configuration of the crypto primitives */
    0U,                                  /* cryIfKeyId                 - Identifier of the CryIf key. */
    CRYPTO_PROCESSING_SYNC               /* processingType             - Determines the synchronous or asynchronous behavior. */
};

/* ---- Crypto job sub-structures for AES 128 ECB Decrypt ---------------------------------------- */
static Crypto_JobPrimitiveInfoType App_JobAes128EcbDecryptPrimitiveInfo =
{
    0U,                                  /* callbackId                 - Identifier of the callback function, to be called, if the configured service finished. */
    &App_Aes128EcbDecryptPrimitiveInfo,  /* primitiveInfo              - Pointer to a structure containing further configuration of the crypto primitives */
    0U,                                  /* cryIfKeyId                 - Identifier of the CryIf key. */
    CRYPTO_PROCESSING_SYNC               /* processingType             - Determines the synchronous or asynchronous behavior. */
};

/* --- Structure of the job to be passed to Crypto driver, requesting Aes128 ECB Encrypt --------- */
static Crypto_JobType App_JobAes128EcbEncrypt =
{
    1U,                                     /* jobId                      - Identifier for the job structure */
    CRYPTO_JOBSTATE_IDLE,                   /* jobState                   - Determines the current job state */
    {
        NULL_PTR,                           /* inputPtr                   - Pointer to the input data. */
        0,                                  /* inputLength                - Contains the input length in bytes. */
        NULL_PTR,                           /* secondaryInputPtr          - Pointer to the secondary input data (for MacVerify, SignatureVerify). */
        0U,                                 /* secondaryInputLength       - Contains the secondary input length in bytes. */
        NULL_PTR,                           /* tertiaryInputPtr           - Pointer to the tertiary input data (for MacVerify, SignatureVerify). */
        0U,                                 /* tertiaryInputLength        - Contains the tertiary input length in bytes. */
        NULL_PTR,                           /* outputPtr                  - Pointer to the output data. */
        NULL_PTR,                           /* outputLengthPtr            - Holds a pointer to a memory location containing the output length in bytes. */
        NULL_PTR,                           /* secondaryOutputPtr         - Pointer to the secondary output data. */
        NULL_PTR,                           /* secondaryOutputLengthPtr   - Holds a pointer to a memory location containing the secondary output length in bytes. */
        NULL_PTR,                           /* verifyPtr                  - Output pointer to a memory location holding a Crypto_VerifyResultType */
        CRYPTO_OPERATIONMODE_SINGLECALL,    /* mode                       - Indicator of the mode(s)/operation(s) to be performed */
        0U,                                 /* cryIfKeyId                 - Holds the CryIf key id for key operation services. */
        0U,                                 /* targetCryIfKeyId           - Holds the target CryIf key id for key operation services. */
    },
    &App_JobAes128EcbEncryptPrimitiveInfo,  /* jobPrimitiveInfo           - Pointer to a structure containing further information, which depends on the job and the crypto primitive */
    NULL_PTR,                               /* jobRedirectionInfoRef      - Pointer to a structure containing further information on the usage of keys as input and output for jobs. */
    0U,                                     /* cryptoKeyId                - Identifier of the Crypto Driver key. The identifier shall be written by the Crypto Interface */
    0U,                                     /* targetCryptoKeyId          - Target identifier of the Crypto Driver key. The identifier shall be written by the Crypto Interface. */
    0U                                      /* jobPriority                - Specifies the importance of the job (the higher, the more important). */
};

/* --- Structure of the job to be passed to Crypto driver, requesting Aes128 ECB Encrypt --------- */
static Crypto_JobType App_JobAes128EcbDecrypt =
{
    2U,                                     /* jobId                      - Identifier for the job structure */
    CRYPTO_JOBSTATE_IDLE,                   /* jobState                   - Determines the current job state */
    {
        NULL_PTR,                           /* inputPtr                   - Pointer to the input data. */
        0,                                  /* inputLength                - Contains the input length in bytes. */
        NULL_PTR,                           /* secondaryInputPtr          - Pointer to the secondary input data (for MacVerify, SignatureVerify). */
        0U,                                 /* secondaryInputLength       - Contains the secondary input length in bytes. */
        NULL_PTR,                           /* tertiaryInputPtr           - Pointer to the tertiary input data (for MacVerify, SignatureVerify). */
        0U,                                 /* tertiaryInputLength        - Contains the tertiary input length in bytes. */
        NULL_PTR,                           /* outputPtr                  - Pointer to the output data. */
        NULL_PTR,                           /* outputLengthPtr            - Holds a pointer to a memory location containing the output length in bytes. */
        NULL_PTR,                           /* secondaryOutputPtr         - Pointer to the secondary output data. */
        NULL_PTR,                           /* secondaryOutputLengthPtr   - Holds a pointer to a memory location containing the secondary output length in bytes. */
        NULL_PTR,                           /* verifyPtr                  - Output pointer to a memory location holding a Crypto_VerifyResultType */
        CRYPTO_OPERATIONMODE_SINGLECALL,    /* mode                       - Indicator of the mode(s)/operation(s) to be performed */
        0U,                                 /* cryIfKeyId                 - Holds the CryIf key id for key operation services. */
        0U,                                 /* targetCryIfKeyId           - Holds the target CryIf key id for key operation services. */
    },
    &App_JobAes128EcbDecryptPrimitiveInfo,  /* jobPrimitiveInfo           - Pointer to a structure containing further information, which depends on the job and the crypto primitive */
    NULL_PTR,                               /* jobRedirectionInfoRef      - Pointer to a structure containing further information on the usage of keys as input and output for jobs. */
    0U,                                     /* cryptoKeyId                - Identifier of the Crypto Driver key. The identifier shall be written by the Crypto Interface */
    0U,                                     /* targetCryptoKeyId          - Target identifier of the Crypto Driver key. The identifier shall be written by the Crypto Interface. */
    0U                                      /* jobPriority                - Specifies the importance of the job (the higher, the more important). */
};

/* ----------------------------------------------------------------------------------------------- */
/*    LOCAL VARIABLES related to the 'Application' part of the example                             */
/* ----------------------------------------------------------------------------------------------- */
static uint8_t g_imageReady   = false;
static uint8_t enable_encrypt = false;
static uint8_t enable_tx      = false;
static uint8_t EncryptedImage[IMAGE_SIZE];



/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
static void App_Memset(void* pDest, uint8  u8Value, uint32 u32Size);

/* ----------------------------------------------------------------------------------------------- */
/*    LOCAL FUNCTION PROTOTYPES related to the 'AES128 encrypt/decrypt' part of the example        */
/* ----------------------------------------------------------------------------------------------- */
static void App_PrepareAes128EcbEncryptJob
(
    uint32  u32KeyId,
    uint8*  pPlainText,
    uint32  u32PlainTextSize,
    uint8*  pCipherText,
    uint32* pu32CipherTextSize
);

static void App_PrepareAes128EcbDecryptJob
(
    uint32  u32KeyId,
    uint8*  pCipherText,
    uint32  u32CipherTextSize,
    uint8*  pPlainText,
    uint32* pu32PlainTextSize
);



/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

/******************************************************************************
* @brief    RX callback handler for processing received Ethernet frames.
*
* @details  This function is invoked when a frame is received on the specified
*           EMAC instance and channel. It performs the following operations:
*
*           - Continuously reads all available frames from the RX queue.
*           - Extracts PAYLOAD_SIZE bytes from each frame after the Ethernet
*             header (starting at HEADER_SIZE).
*           - Appends the extracted data into the global EncryptedImage buffer.
*           - Tracks the total number of bytes received and sets g_imageReady to
*             true once IMAGE_SIZE bytes have been assembled.
*           - Returns the buffer descriptor back to the GMAC driver for reuse.
*
*           Notes:
*           - The function does not validate payload length; it assumes each
*             received frame contains at least HEADER_SIZE + PAYLOAD_SIZE bytes.
*           - EncryptedImage must be large enough to hold IMAGE_SIZE bytes.
*           - bytes_received wraps back to 0 when a complete image is collected.
*
* @param    instance   GMAC hardware instance index.
* @param    channel    Receive channel (queue) from which frames are processed.
******************************************************************************/
void emac_rx_callback(uint8 instance, uint8 channel)
{
    Gmac_Ip_BufferType eBuff;
    Gmac_Ip_RxInfoType eRxInfo;
    static uint32_t bytes_received = 0u;

    while(GMAC_STATUS_RX_QUEUE_EMPTY != Gmac_Ip_ReadFrame(INST_GMAC_0, channel, &eBuff, &eRxInfo))
    {
        for(uint16_t i=0; i<PAYLOAD_SIZE; i++)
        {
            EncryptedImage[bytes_received + i] = eBuff.Data[HEADER_SIZE + i];
        }
        bytes_received += PAYLOAD_SIZE;
        if(bytes_received >= IMAGE_SIZE)
        {
            bytes_received = 0u;
            g_imageReady = true;
        }
        Gmac_Ip_ProvideRxBuff(instance, channel, &eBuff);
    }
}

/***************************************************************************//*!
* @brief
* @details
* @param
*******************************************************************************/
void PIT0_Ch0_Notification(void){}



/*==================================================================================================
*                                       LOCAL FUNCTIONS
===================================================================================================*/
/* Utility functions */
static void App_Memset(void* pDest, uint8 u8Value, uint32 u32Size)
{
    uint8* ptr = (uint8*)pDest;
    for(uint32_t u32Counter = 0U; u32Counter < u32Size; u32Counter++)
    {
        *ptr = u8Value;
        ptr++;
    }
}

/* ----------------------------------------------------------------------------------------------- */
/*    LOCAL FUNCTIONS related to the 'AES128 encrypt/decrypt' part of the example                  */
/* ----------------------------------------------------------------------------------------------- */
static void App_PrepareAes128EcbEncryptJob
(
    uint32  u32KeyId,             /* IN     - Identifier of the used Crypto key                                                */
    uint8*  pPlainText,           /* IN     - Pointer to the buffer storing the plain text                                     */
    uint32  u32PlainTextSize,     /* IN     - Size of the plain text                                                           */
    uint8*  pCipherText,          /* IN     - Pointer to the buffer where the cipherText will be stored                        */
    uint32* pu32CipherTextSize    /* IN/OUT - IN:  Contains the max size of the app buffer where the cipher text will be stored
                                              OUT: Is updated by the Crypto driver with the actual size of the cipher text     */
)
{
    App_JobAes128EcbEncryptPrimitiveInfo.cryIfKeyId                 = u32KeyId;
    App_JobAes128EcbEncrypt.jobPrimitiveInputOutput.inputPtr        = pPlainText;
    App_JobAes128EcbEncrypt.jobPrimitiveInputOutput.inputLength     = u32PlainTextSize;
    App_JobAes128EcbEncrypt.jobPrimitiveInputOutput.outputPtr       = pCipherText;
    App_JobAes128EcbEncrypt.jobPrimitiveInputOutput.outputLengthPtr = pu32CipherTextSize;
}

static void App_PrepareAes128EcbDecryptJob
(
    uint32  u32KeyId,            /* IN     - Identifier of the used Crypto key                                                 */
    uint8*  pCipherText,         /* IN     - Pointer to the buffer storing the cipher text                                     */
    uint32  u32CipherTextSize,   /* IN     - Size of the cipher text                                                           */
    uint8*  pPlainText,          /* IN     - Pointer to the buffer where the plain text will be stored                         */
    uint32* pu32PlainTextSize    /* IN/OUT - IN:  Contains the max size of the app buffer where the plain text will be stored
                                             OUT: Is updated by the Crypto driver with the actual size of the plain text       */
)
{
    App_JobAes128EcbDecryptPrimitiveInfo.cryIfKeyId                 = u32KeyId;
    App_JobAes128EcbDecrypt.jobPrimitiveInputOutput.inputPtr        = pCipherText;
    App_JobAes128EcbDecrypt.jobPrimitiveInputOutput.inputLength     = u32CipherTextSize;
    App_JobAes128EcbDecrypt.jobPrimitiveInputOutput.outputPtr       = pPlainText;
    App_JobAes128EcbDecrypt.jobPrimitiveInputOutput.outputLengthPtr = pu32PlainTextSize;
}

/* ----------------------------------------------------------------------------------------------- */
/*    LOCAL FUNCTIONS related to the 'Application' part of the example                             */
/* ----------------------------------------------------------------------------------------------- */
/******************************************************************************
 * @brief   Initializes and configures the LPSPI1 peripheral in master mode.
 *
 *          This function sets up key timing parameters (clock division,
 *          PCS-to-SCK delays, SCK-to-PCS delays, and inter-transfer delays),
 *          configures polarity options, enables the module, and initializes
 *          transmit control and FIFO behavior for an 8‑bit frame transfer
 *          using PCS[3].
 *
 * @details The configuration includes:
 *          - Master mode enable
 *          - SCK cycle: (1 + 1) = 2 cycles to total SCK period = 8 cycles of
 *            the 80 MHz functional clock (10 MHz SCK)
 *          - PCS/SCK timing delays based on CCR fields
 *          - Active low PCS polarity
 *          - 8 bit frame size, RX masked, PCS = 3
 *          - FIFO watermarks configured for immediate flag assertion
 *
 * @return  None.
 *****************************************************************************/
static void App_LPSPI1_Setup(void)
{
    uint32_t writedata = 0u;

    IP_LPSPI_1->CFGR1 |= LPSPI_CFGR1_MASTER_MASK; /* MASTER=1: Master mode */

    IP_LPSPI_1->CCR |= LPSPI_CCR_SCKDIV(1) /* SCKDIV=6: SCK cycle is 2+6 = 8 cycles of 80MHz thus 10MHz */
                    | LPSPI_CCR_SCKPCS(1)  /* SCKPCS=1: SCK to PCS Delay is (1 + 1) = 2 buad clock cycles */
                    | LPSPI_CCR_PCSSCK(2)  /* PCSSCK=1: PCS to SCK Delay is (2 + 1) = 3 buad clock cycles */
                    | LPSPI_CCR_DBT(0);    /* DBT=4: Delay Between Transfers is (0 + 2) = 2 buad clock cycles */

    IP_LPSPI_1->CFGR1 &= ~LPSPI_CFGR1_PCSPOL_MASK; /* PCSPOL=0: The PCSx is active low */

    IP_LPSPI_1->CR |= LPSPI_CR_MEN_MASK; /* MEN=1: Module is enabled */

    writedata |= LPSPI_TCR_FRAMESZ(7) /* FRAMESZ=7: Frame size is 7+1 = 8bit  */
              | LPSPI_TCR_RXMSK_MASK  /* Receive data is masked (receive data is not stored in receive FIFO). */
              | LPSPI_TCR_PCS(3);     /* PCS=1: Transfer using LPSPI_PCS[3] */

    IP_LPSPI_1->TCR = writedata;                /* Configure TCR */
    IP_LPSPI_1->FCR &= ~LPSPI_FCR_RXWATER_MASK; /* RXWATER=0: The Receive Data Flag is set whenever the number of words in the receive FIFO is greater than 0 */
    IP_LPSPI_1->FCR &= ~LPSPI_FCR_TXWATER_MASK; /* TXWATER=0: The Transmit Data Flag is set whenever the number of words in the transmit FIFO is equal or less than 0 */
}

#if (TX_BOARD)
/******************************************************************************
* @brief    Build an Ethernet frame header and payload into a transmit buffer.
*
* @details  Composes an Ethernet frame in txData with the following layout:
*           - Bytes [0..5]  : Source MAC address copied from src (6 bytes)
*           - Bytes [6..11] : Destination MAC address copied from dst (6 bytes)
*           - Bytes [12..13]: Ethertype in network byte order (HTONS(ethtype))
*           - Bytes [14..]  : Payload bytes (if payload is not NULL)
*
* @param    src       Pointer to the 6-byte source MAC address.
* @param    dst       Pointer to the 6-byte destination MAC address.
* @param    ethtype   Ethernet type field.
* @param    payload   Pointer to payload buffer to copy after the header.
* @param    pl_size   Size (in bytes) of @p payload to copy.
* @param    txData    Pointer to the output buffer where the frame is built.
******************************************************************************/
static void App_CreateEthernetFrame
(
        uint8_t *dst,
        uint8_t *src,
        uint16_t ethtype,
        const uint8_t *payload,
        uint16 pl_size,
        uint8_t *txData
)
{
    /* MAC Destination (6 bytes) */
    for(uint8_t i=0u; i<6u; i++)
    {
        txData[i] = dst[i];
    }

    /* MAC Source (6 bytes) */
    for(uint8_t i=0u; i<6u; i++)
    {
        txData[i+6u] = src[i];
    }

    /* Ethertype (2 bytes) */
    *(uint16_t *)&txData[12u] = HTONS(ethtype);

    /* Payload */
    if(payload != NULL_PTR)
    {
        for(uint16_t i=0u; i<pl_size; i++)
        {
            txData[i+HEADER_SIZE] = payload[i];
        }
    }
}



/******************************************************************************
* @brief    Encrypts the entire image buffer using AES 128 in ECB mode.
*
* @details  Processes the image in 64 byte blocks, encrypting each block with
*           AES 128 ECB using the configured key. The function operates as
*           follows:
*
*           - Clears the AES result buffer before each full encryption pass to
*             ensure result integrity.
*           - Iterates through the global image buffer in chunks of 64 bytes.
*           - Prepares an AES 128 ECB encryption job for the Crypto driver,
*             specifying:
*                • Key identifier
*                • Input block (64 bytes)
*                • Output buffer for encrypted data
*                • Maximum result size
*           - Submits the job to the Crypto driver via
*             Crypto_43_HSE_ProcessJob().
*           - Copies the encrypted 64 byte block into the global EncryptedImage
*             buffer at the corresponding offset.
*
*           Notes:
*           - The image size must be a multiple of 64 bytes.
*           - App_au8Aes128EcbResult must provide at least
*             APP_AES128_ECB_RESULT_SIZE bytes.
*           - This function does not perform padding or block size validation.
*
* @param    None. Operates on global image buffers and Crypto driver objects.
******************************************************************************/
static void App_EncryptImage(void)
{
    /* This variable will be used to inform Crypto driver about the max length
     * in bytes of the buffer where it can put the result of the encryption */
    App_u32Aes128EcbResultSize = APP_AES128_ECB_RESULT_SIZE;
    /* Clear the result buffer, in order to be able to check the successful
     * result of encryption */
    App_Memset(App_au8Aes128EcbResult, 0u, APP_AES128_ECB_RESULT_SIZE);

    for(uint32_t off=0u; off<IMAGE_SIZE; off+=64)
    {
        /* Prepare the information in the job to be sent to Crypto driver.
         * Defines keys, main buffer, and encrypted buffer */
        App_PrepareAes128EcbEncryptJob(APP_AES128_KEY_ID,
                                       &ImageDataAuto[off],
                                       64u,
                                       App_au8Aes128EcbResult,
                                       &App_u32Aes128EcbResultSize);

        /* Request Crypto driver to perform AES128 Encryption */
        Crypto_43_HSE_ProcessJob(APP_SYMMETRIC_CDO_ID, &App_JobAes128EcbEncrypt);
        for(uint8_t i=0u; i<64u; i++)
        {
            EncryptedImage[off+i] = App_au8Aes128EcbResult[i];
        }
    }
}
#endif



#if RX_BOARD
/******************************************************************************
* @brief    Decrypts the entire encrypted image buffer using AES 128 in ECB mode.
*
* @details  Processes the encrypted image in 64 byte blocks and decrypts each
*           block through the Crypto driver. The function operates as follows:
*
*           - Clears the AES result buffer before starting the full decryption
*             process to ensure output integrity.
*           - Iterates through the encrypted image buffer in 64 byte segments.
*           - Prepares an AES 128 ECB decryption job with:
*                • Key identifier
*                • Input block from EncryptedImage[]
*                • Output buffer for decrypted data
*                • Maximum result size variable
*           - Submits the job to the Crypto driver using
*             Crypto_43_HSE_ProcessJob().
*           - Copies the 64 byte decrypted block back into the EncryptedImage
*             buffer at the corresponding offset.
*
*           Notes:
*           - IMAGE_SIZE must be a multiple of 64 bytes.
*           - App_au8Aes128EcbResult must be at least
*             APP_AES128_ECB_RESULT_SIZE bytes in size.
*           - No padding or block boundary checks are performed.
*
* @param    None. Operates entirely on global encrypted image buffers and
*           Crypto driver job structures.
******************************************************************************/
static void App_DecryptImage(void)
{
    /* Clear the result buffer, in order to be able to check the successful
     * result of encryption */
    App_Memset(App_au8Aes128EcbResult, 0u, APP_AES128_ECB_RESULT_SIZE);

    for(uint32_t off=0u; off<IMAGE_SIZE; off+=64)
    {
        /* This variable will be used to inform Crypto driver about the max length
         * in bytes of the buffer where it can put the result of the encryption */
        App_u32Aes128EcbResultSize = APP_AES128_ECB_RESULT_SIZE;

        /* Prepare the information in the job to be sent to Crypto driver.
         * Defines keys, main buffer, and encrypted buffer */
        App_PrepareAes128EcbDecryptJob(APP_AES128_KEY_ID,
                                       &EncryptedImage[off],
                                       64u,
                                       App_au8Aes128EcbResult,
                                       &App_u32Aes128EcbResultSize);

        /* Request Crypto driver to perform AES128 Decryption */
        Crypto_43_HSE_ProcessJob(APP_SYMMETRIC_CDO_ID,
                                 &App_JobAes128EcbDecrypt);
        /* Copy the 64 bytes to the image sized array */
        for(uint8_t i=0u; i<64u; i++)
        {
            EncryptedImage[off+i] = App_au8Aes128EcbResult[i];
        }
    }
}
#endif



static void APP_EncryptButton(void)
{
    static uint8_t encrypt_button = false;

#if INTERNAL_BUTTONS
    encrypt_button = Siul2_Dio_Ip_ReadPin(SW2_PORT, SW2_PIN);
#endif

#if EXTERNAL_BUTTONS
    encrypt_button = Siul2_Dio_Ip_ReadPin(EXT_BUTTON1_PORT, EXT_BUTTON1_PIN);
#endif

    enable_encrypt = (1u == encrypt_button) ? true : false;
}



static void APP_TransmitButton(void)
{
    static uint8_t transmit_button = false;
    static uint8_t transmit_once   = false;

#if INTERNAL_BUTTONS
    transmit_button = Siul2_Dio_Ip_ReadPin(SW3_PORT, SW3_PIN);
#endif

#if EXTERNAL_BUTTONS
    transmit_button = Siul2_Dio_Ip_ReadPin(EXT_BUTTON2_PORT, EXT_BUTTON2_PIN);
#endif

    if(true == transmit_button && true == transmit_once)
    {
        enable_tx = true;
        transmit_once = false;
    }
    if(false == transmit_button)
    {
        transmit_once = true;
    }
}



int main(void)
{
    Std_ReturnType RetVal  = 0;

#if TX_BOARD
    uint32_t tx_offset = 0u;

    uint8_t src_mac[6u] = {0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u};
    uint8_t dst_mac[6u] = {0x01u, 0x00u, 0x5Eu, 0x7Fu, 0x00u, 0x01u};
    Gmac_Ip_BufferType tx_buffer = {0u};
    Gmac_Ip_TxInfoType tx_info   = {0u};
    Gmac_Ip_StatusType status    = 0u;
    Gmac_Ip_TxOptionsType tx_options =
    {
            TRUE,
            GMAC_CRC_AND_PAD_INSERTION,
            GMAC_CHECKSUM_INSERTION_IP | GMAC_CHECKSUM_INSERTION_PROTO_PSEUDOH
    };
#endif

    /* ===================================================================== */
    /*                          Initialization                               */
    /* ===================================================================== */
    /* Initialization of all pins declared through ConfigTool */
    Siul2_Port_Ip_Init(NUM_OF_CONFIGURED_PINS_PortContainer_0_BOARD_InitPeripherals,
                       g_pin_mux_InitConfigArr_PortContainer_0_BOARD_InitPeripherals);

    /* As the Ethernet PHY starts in reset, this loop gives enough time to exit
     * reset. If not, emac status could return "GMAC_STATUS_TIMEOUT" */
    for(uint32_t i=0; i<99999u; ++i);

    /* Initialize clocks. TJA1103 must be already initialized to provide 50 MHz
     * reference clock */
    IP_DCM_GPR->DCMRWF1 = (IP_DCM_GPR->DCMRWF1
                        & ~DCM_GPR_DCMRWF1_MAC_CONF_SEL_MASK)
                        | DCM_GPR_DCMRWF1_MAC_CONF_SEL(2U);
    Clock_Ip_Init(&Clock_Ip_aClockConfig[0]);
   	IP_SIUL2->MSCR[1] |= SIUL2_MSCR_OBE(1);
   	IP_SIUL2->GPDO1 = 0;

   	/* Initialize SPI channel 1 for LCD screen*/
   	App_LPSPI1_Setup();
   	/* Initialize LCD sceen */
   	initDisplay();

   	/* Initialize OsIf component. It'll be used to measure timeouts while
   	 * waiting for HSE to respond to synchronous requests */
   	OsIf_Init(NULL_PTR);
   	/* Initialize Crypto driver */
   	Crypto_43_HSE_Init(NULL_PTR);
   	/* Initialize interrupt controller driver */
   	IntCtrl_Ip_Init(&IntCtrlConfig_0);
   	/* Install ISRs */
   	IntCtrl_Ip_InstallHandler(EMAC_1_IRQn, &GMAC0_CH_TX_IRQHandler, NULL_PTR);
   	IntCtrl_Ip_InstallHandler(EMAC_2_IRQn, &GMAC0_CH_RX_IRQHandler, NULL_PTR);
   	IntCtrl_Ip_InstallHandler(EMAC_3_IRQn, &GMAC0_Safety_IRQHandler, NULL_PTR);
   	/* Initialize EMAC instance */
   	Gmac_Ip_Init(INST_GMAC_0, &Gmac_0_ConfigPB);
   	/* Enable MDIO interface (CSR interface input clock is AIPS_PLAT_CLK @80MHz) */
   	Gmac_Ip_EnableMDIO(INST_GMAC_0, FALSE, 80000000u);

    /* Format HSE key catalogs (RAM + NVM) */
    RetVal = Crypto_43_HSE_Exts_FormatKeyCatalogs();
    App_SetSuccessStatus((Std_ReturnType)E_OK == RetVal);

    /* Load the value of the first AES128 key into HSE */
    RetVal = Crypto_43_HSE_KeyElementSet(APP_AES128_KEY_ID,
                                         KEY_MATERIAL_ELEMENT_ID_U32,
                                         App_au8Aes128EcbKey_1,
                                         APP_AES128_KEY_SIZE);

    App_SetSuccessStatus((Std_ReturnType)E_OK == RetVal);

    /* Mark the key as valid, so it can be used by Crypto driver in
     * future job requests */
    RetVal = Crypto_43_HSE_KeySetValid(APP_AES128_KEY_ID);
    App_SetSuccessStatus((Std_ReturnType)E_OK == RetVal);

#if TX_BOARD
    fillImage(ImageDataAuto);
    App_EncryptImage();
    /* Setup the frame with the Mac address and size */
    Gmac_Ip_GetMacAddr(INST_GMAC_0, src_mac);
    /* Request a buffer of at least 1024 bytes */
    tx_buffer.Length = FRAME_SIZE;
    status = Gmac_Ip_GetTxBuff(INST_GMAC_0, 0u, &tx_buffer, NULL_PTR);
#endif

    /* ===================================================================== */
    /*                          Infinte loop                                 */
    /* ===================================================================== */
    while(1)
    {
        if(true == g_imageReady)
        {
#if RX_BOARD
            APP_EncryptButton();
            if(true == enable_encrypt)
            {
                App_DecryptImage();
            }
#endif
            fillImage(EncryptedImage);
            g_imageReady = false;
        }

#if TX_BOARD
        APP_EncryptButton();
        APP_TransmitButton();

        if(GMAC_STATUS_SUCCESS == status && true == enable_tx)
        {
            tx_buffer.Length = FRAME_SIZE;
            status = Gmac_Ip_GetTxBuff(INST_GMAC_0, 0u, &tx_buffer, NULL_PTR);

            if(true == enable_encrypt)
            {
                App_CreateEthernetFrame(src_mac, dst_mac, ETHERTYPE, &EncryptedImage[tx_offset], PAYLOAD_SIZE, tx_buffer.Data);
            }
            else
            {
                App_CreateEthernetFrame(src_mac, dst_mac, ETHERTYPE, &ImageDataAuto[tx_offset], PAYLOAD_SIZE, tx_buffer.Data);
            }

            /* Send the frame */
            tx_buffer.Length = HEADER_SIZE + PAYLOAD_SIZE;
            Gmac_Ip_SendFrame(INST_GMAC_0, 0u, &tx_buffer, &tx_options);

            /* Wait until the frame is transmitted */
            do{
                status = Gmac_Ip_GetTransmitStatus(INST_GMAC_0, 0u, &tx_buffer, &tx_info);
            }while(GMAC_STATUS_BUSY == status);

            tx_offset += PAYLOAD_SIZE;
            if(IMAGE_SIZE <= tx_offset)
            {
                enable_tx = false;
                tx_offset = 0u;
            }
        }
#endif
    }
    return 0;
}

#ifdef __cplusplus
}
#endif

/** @} */
