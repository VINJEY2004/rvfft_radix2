//
// Copyright VINJEY Software Systems Pvt. Ltd, All Rights Reserved.
//
// All rights reserved. Any attempt or participation in deciphering, decoding,
// reverse engineering or in any way altering the source code is strictly
// prohibited, unless the prior written consent of VINJEY is obtained.
//
// Filename         :  vt2f_fft_rv_q31w.c
// Description      :  Wrapper for assembly code
// Version Number   :  1.0
//

#include "vfft.h"

// Assembly function prototypes
void VCFFT_dit2_in_q31_int(vq31 *in, vq31 *twiddle, int stages);
void VCFFT_dit2_in_q31s_int(vq31 *in, vq31 *twiddle, int stages);

VINJEY_CODE_SECTION(VCFFT_dit2_in_q31_asm, ".fftCode")
void VCFFT_dit2_in_q31_asm(vq31 *in, vq31 *twiddle, vuint16 *brevTab, int brevSz, int N)
{
    // Bit reversal sorting
    VFFT_bsort_q31(in, brevTab, brevSz);

    // Assembly implementation
    VCFFT_dit2_in_q31_int(in, twiddle, VFFT_ilog2(N));
}

VINJEY_CODE_SECTION(VCFFT_dit2_in_q31s_asm, ".fftCode")
void VCFFT_dit2_in_q31s_asm(vq31 *in, vq31 *twiddle, vuint16 *brevTab, int brevSz, int N)
{
    // Bit reversal sorting
    VFFT_bsort_q31(in, brevTab, brevSz);

    // Assembly implementation
    VCFFT_dit2_in_q31s_int(in, twiddle, VFFT_ilog2(N));
}
