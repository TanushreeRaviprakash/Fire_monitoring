/**
 * @file datatypes.h
 * @brief Interface to define data types typedefs.
 * Version No. Change No.   Author/    Date        Description of Change(s)
 *             (CR/PR_XXX)  Modifier
 * ----------- ------------ ---------- ----------- --------------------------------------------------
 *.
 */
#ifndef DATATYPES_H
#define DATATYPES_H

/* =================================================================================================
 *   Include Files
 * =================================================================================================
 */
#ifndef CMSIS_OS_H
#include "cmsis_os.h"
#endif

#ifndef QUEUE_H
#include "queue.h"
#endif

#ifndef SEMPHR_H
#include "semphr.h"
#endif

#ifndef MAIN_H
#include "main.h"
#endif

#ifndef DATATYPES_H
#include "datatypes.h"
#endif

#ifndef STRING_H
#include "string.h"
#endif

#ifndef STDARG_H_
#include "stdarg.h"
#endif

#ifndef STDIO_H_
#include "stdio.h"
#endif


#ifndef STDBOOL_H_
#include "stdbool.h"
#endif

#ifndef STDLIB_H_
#include "stdlib.h"
#endif

#ifndef CMSIS_OS2_H
#include "cmsis_os2.h"
#endif
/* =================================================================================================
 *   Public Data Types
 * =================================================================================================
 */

typedef unsigned char    UINT8;
typedef unsigned short   UINT16;
typedef unsigned long    UINT32;
typedef signed   char    SINT8;
typedef signed   short   SINT16;
typedef signed   long    SINT32;
typedef unsigned char    BITFIELD;
typedef unsigned char    BOOLEAN;
typedef float            FLOAT32;
typedef double           FLOAT64;

/* =================================================================================================
 *   Public Defines and Macros
 * =================================================================================================
 */
/* =================================================================================================
 *   Public Function Prototypes
 * =================================================================================================
 */

#endif /* DATATYPES_H */
/** @} */
