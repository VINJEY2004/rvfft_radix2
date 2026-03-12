//
// Copyright VINJEY Software Systems Pvt. Ltd, All Rights Reserved.
//
// All rights reserved. Any attempt or participation in deciphering, decoding,
// reverse engineering or in any way altering the source code is strictly
// prohibited, unless the prior written consent of VINJEY is obtained.
//
// Filename         :  vt2f_fft_va_f64.c
// Description      :  Different variations of Fast Fourier Transform with 
//                     double precision floating point
// Version Number   :  1.0
//

#include "vfft.h"

// Function suffix
#define FS                                       f64

// Value of 1/sqrt(2)
#define ISQRT2                                   VFFT_ISQRT_2

// Value of cos(pi/8)
#define CPI_8                                    VFFT_CPI_8

// Value of sin(pi/8)
#define SPI_8                                    VFFT_SPI_8

#define CPI_8_in3                                VFFT_CPI_8

#define SPI_8_in3                                VFFT_SPI_8

#define ISQRT2_in3                               VFFT_ISQRT_2

#define C_PLS_S                                  VFFT_COS_PLS_SIN_8

#define C_MIN_S                                  VFFT_COS_MIN_SIN_8

// Function Name with suffix
#define FXN_NAME_IMPL(NAME, SUFFIX)              NAME##_##SUFFIX
#define FXN_NAME(NAME, SUFFIX)                   FXN_NAME_IMPL(NAME, SUFFIX)

// Data type
#define VFFT_DType                               vfloat64

// Shift for integer data types, nop for floating point
#define VFFT_scale(a, b)                         (a)

// Left shift for integer data types, nop for floating point
#define VFFT_lscale(a, b)                        (a)

// Multiplication that corresponds to q31 for unscaled and q32 for scaled
#define VFFT_mpy1(a, b)                          ((a) * (b))
#define VFFT_mpy2(a, b)                          ((a) * (b))

#ifdef ESPRESSIF_MCU
#include <vt2f_fft_cmn.c>
#else
#include <../source/va/vt2f_fft_cmn.c>
#endif
