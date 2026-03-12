//
// Copyright VINJEY Software Systems Pvt. Ltd, All Rights Reserved.
//
// All rights reserved. Any attempt or participation in deciphering, decoding,
// reverse engineering or in any way altering the source code is strictly
// prohibited, unless the prior written consent of VINJEY is obtained.
//
// Filename         :  fft_q31s.c
// Description      :  Different variations of Fast Fourier Transform fixed 
//                     point implementation with scaling
// Version Number   :  1.0
//

#include "vfft.h"

// Function suffix
#define FS                                       q31s

// Value of 1/sqrt(2)
#define ISQRT2                                   VFFT_ISQRT_2_FX

// Value of cos(pi/8)
#define CPI_8                                    VFFT_CPI_8_FX

// Value of sin(pi/8)
#define SPI_8                                    VFFT_SPI_8_FX

#define CPI_8_in3                                VFFT_CPI_8_in3_FX

#define SPI_8_in3                                VFFT_SPI_8_in3_FX

#define ISQRT2_in3                               VFFT_ISQRT_2_in3_FX

#define C_PLS_S                                  VFFT_COS_PLS_SIN_8_FX

#define C_MIN_S                                  VFFT_COS_MIN_SIN_8_FX 

// Function Name with suffix
#define FXN_NAME_IMPL(NAME, SUFFIX)              NAME##_##SUFFIX
#define FXN_NAME(NAME, SUFFIX)                   FXN_NAME_IMPL(NAME, SUFFIX)

// Data type
#define VFFT_DType                               vq31

// Shift for scaling
#define VFFT_scale(a, b)                         ((a) >> (b))

// Left shift for integer data types, nop for floating point
#define VFFT_lscale(a, b)                        ((a) << (b))

// Multiplication that corresponds to q31 for unscaled and q32 for scaled
#define VFFT_mpy1(a, b)                          VCFFT_q31s(a, b)
#define VFFT_mpy2(a, b)                          VCFFT_q31s(a, b)

//
// VCFFT_q31s
//     Perform q31 multiplication
//

static vq31 VCFFT_q31s(vq31 a, vq31 b)
{
    return ((vint64)a * b) >> 32;
}

#ifdef ESPRESSIF_MCU
#include <vt2f_fft_cmn.c>
#else
#include <../source/va/vt2f_fft_cmn.c>
#endif
