/**
 * @file hmac_cryptographic_application.h
 * @brief Interface to define data types typedefs.
 * Version No. Change No.   Author/    Date        Description of Change(s)
 *             (CR/PR_XXX)  Modifier
 * ----------- ------------ ---------- ----------- --------------------------------------------------
 * Rev:1.0					mwasimarfath	23-Aug-2023	Generated file hmac_cryptographic_application.
 */
#ifndef HMAC_CRYPTOGRAPHIC_APPLICATION_H
#define HMAC_CRYPTOGRAPHIC_APPLICATION_H

/* =================================================================================================
 *   Include Files
 * =================================================================================================
 */

#ifndef CMOX_CRYPTO_H
#include "cmox_crypto.h"
#endif

#ifndef CMOX_INIT_H
#include "cmox_init.h"
#endif

/* =================================================================================================
 *   Public Data Types
 * =================================================================================================
 */
typedef enum
{
   HCA_INIT_FAIL = 0,
   HCA_INIT_PASS,
   HCA_AUTH_FAIL,
   HCA_AUTH_PASS,
   HCA_AUTH_APPEND_FAIL,
   HCA_AUTH_APPEND_PASS,
}HCA_Responce_T;

/* =================================================================================================
 *   Public Defines and Macros
 * =================================================================================================
 */
#define HMAC_TAG_SIZE 32   //bytes
#define HMAC_KEY_SIZE 40   //bytes
/* =================================================================================================
 *   Public Function Prototypes
 * =================================================================================================
 */
void HCA_init(void);
HCA_Responce_T HCA_Firmware_Authentication(UINT8* received_hmac);
extern const uint8_t HCA_Default_HMAC_Key[HMAC_KEY_SIZE];

#endif /* LED_APPLICATION_H */
/** @} */
