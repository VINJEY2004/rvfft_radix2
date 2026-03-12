//
// Copyright VINJEY Software Systems Pvt. Ltd, All Rights Reserved.
//
// All rights reserved. Any attempt or participation in deciphering, decoding,
// reverse engineering or in any way altering the source code is strictly
// prohibited, unless the prior written consent of VINJEY is obtained.
//
// Filename         :  vt2f_fft_rv_f32w.c
// Description      :  Wrapper for assembly code
// Version Number   :  1.0
//

#include "vfft.h"

// Assembly function prototypes
void VCFFT_dit2_in_f32_int(vfloat32 *in, vfloat32 *twiddle, int stages);
void VCFFT_dit2_in_f64_int(vfloat64 *in, vfloat64 *twiddle, int stages);

VINJEY_CODE_SECTION(VCFFT_dit2_in_f32_asm, ".fftCode")
void VCFFT_dit2_in_f32_asm(vfloat32 *in, vfloat32 *twiddle, vuint16 *brevTab, int brevSz, int N)
{
    // Bit reversal sorting
    VFFT_bsort_f32(in, brevTab, brevSz);

    // Assembly implementation
    VCFFT_dit2_in_f32_int(in, twiddle, VFFT_ilog2(N));
}

VINJEY_CODE_SECTION(VCFFT_dit2_in_f64_asm, ".fftCode")
void VCFFT_dit2_in_f64_asm(vfloat64 *in, vfloat64 *twiddle, vuint16 *brevTab, int brevSz, int N)
{
    // Bit reversal sorting
    VFFT_bsort_f64(in, brevTab, brevSz);

    // Assembly implementation
    VCFFT_dit2_in_f64_int(in, twiddle, VFFT_ilog2(N));
}
