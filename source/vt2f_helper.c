//
// Copyright VINJEY Software Systems Pvt. Ltd, All Rights Reserved.
//
// All rights reserved. Any attempt or participation in deciphering, decoding,
// reverse engineering or in any way altering the source code is strictly
// prohibited, unless the prior written consent of VINJEY is obtained.
//
// Filename         :  ffth.c
// Description      :  FFT Helper Routines
// Version Number   :  1.0
//

#include "vfft.h"


//
// VFFT_ilog2
//     Get Number of levels for Radix-2
//

int VFFT_ilog2(int N)
{
    int k = 1;

    while((1 << k) != N)
        k++;

    return k;
}



//////////////////////////////////////////////////////////////////////////////////////////////
//                                        Sorting                                           //
//////////////////////////////////////////////////////////////////////////////////////////////

//
// VFFT_breverse
//     Reversal of given input in bits
//

int VFFT_breverse(int value, int bitcnt)
{
    int i, res = 0;

    for(i = 0; i < bitcnt; i++)
        {
        if((value >> (bitcnt - 1 - i)) & 1)
            res |= (1 << i);
        }

    return res;
}

//
// VFFT_genBitRevTab
//     Bit Reversal Sorting look up table
//

vint VFFT_genBitRevTab(vuint16 *in, int n)
{
    int i, j, bits, k;

    k = 0;
    bits = VFFT_ilog2(n);
    for(i = 0; i < n; i++)
        {
        if((j = VFFT_breverse(i, bits)) != i && i < j)
            {
            in[2*k] = i;
            in[2*k+1] = j;
            k++;
            }
        }

    return k;
}

//
// VFFT_bsort_f32
//     Bit reversal sorting
//

void VFFT_bsort_f32(vfloat32 *in, vuint16 *brevTab, int brevSz)
{
    vfloat32 tre, tim;
    int i, idx1, idx2;

    // Bit reversal sorting
    for(i = 0; i < brevSz; i++)
        {
        idx1 = brevTab[2*i];
        idx2 = brevTab[2*i+1];

        tre = in[2*idx1];
        tim = in[2*idx1+1];

        in[2*idx1] = in[2*idx2];
        in[2*idx1+1] = in[2*idx2+1];

        in[2*idx2] = tre;
        in[2*idx2+1] = tim;
        }
}

//
// VFFT_bsort_f64
//     Bit reversal sorting
//

void VFFT_bsort_f64(vfloat64 *in, vuint16 *brevTab, int brevSz)
{
    vfloat64 tre, tim;
    int i, idx1, idx2;

    // Bit reversal sorting
    for(i = 0; i < brevSz; i++)
        {
        idx1 = brevTab[2*i];
        idx2 = brevTab[2*i+1];

        tre = in[2*idx1];
        tim = in[2*idx1+1];

        in[2*idx1] = in[2*idx2];
        in[2*idx1+1] = in[2*idx2+1];

        in[2*idx2] = tre;
        in[2*idx2+1] = tim;
        }
}

//
// VFFT_bsort_q31
//     Bit reversal sorting
//

void VFFT_bsort_q31(vq31 *in, vuint16 *brevTab, int brevSz)
{
    vq31 tre, tim;
    int i, idx1, idx2;

    // Bit reversal sorting
    for(i = 0; i < brevSz; i++)
        {
        idx1 = brevTab[2*i];
        idx2 = brevTab[2*i+1];

        tre = in[2*idx1];
        tim = in[2*idx1+1];

        in[2*idx1] = in[2*idx2];
        in[2*idx1+1] = in[2*idx2+1];

        in[2*idx2] = tre;
        in[2*idx2+1] = tim;
        }
}

//
// VFFT_bsort_q31s
//     Bit reversal sorting
//

void VFFT_bsort_q31s(vq31 *in, vuint16 *brevTab, int brevSz)
{
    VFFT_bsort_q31(in, brevTab, brevSz);
}

//////////////////////////////////////////////////////////////////////////////////////////////
//                              Twiddle Factor Generation                                   //
//////////////////////////////////////////////////////////////////////////////////////////////

//
// VFFT_genTwiddle2_f64
//     Generate twiddle factors for Radix-2
//

void VFFT_genTwiddle2_f64(vfloat64 *twiddle, int N)
{
    int k, M;

    M = (N >> 1);
    for(k = 0; k < M; k++)
        {
        twiddle[2*k] = cos((3.14159265358979323846 * k)/M);
        twiddle[2*k+1] = -sin((3.14159265358979323846 * k)/M);
        }
}

//
// VFFT_genTwiddle2_f32
//     Generate twiddle factors for Radix-2
//

void VFFT_genTwiddle2_f32(vfloat32 *twiddle, int N)
{
    int k, M;

    M = (N >> 1);
    for(k = 0; k < M; k++)
        {
        twiddle[2*k] = cos((M_PI * k)/M);
        twiddle[2*k+1] = -sin((M_PI * k)/M);
        }
}

//
// VFFT_genTwiddle2_q31
//     Generate twiddle factors for Radix-2
//

void VFFT_genTwiddle2_q31(vq31 *twiddle, int N)
{
    int k, M;

    M = (N >> 1);
    for(k = 0; k < M; k++)
        {
        twiddle[2*k] = VFFT_TO_FIX(cos((M_PI * k)/M), 31);
        twiddle[2*k+1] = VFFT_TO_FIX(-sin((M_PI * k)/M), 31);
        }
}

//
// VFFT_genTwiddle2_3_f64
//     Generate twiddle factors for Radix-2
//

void VFFT_genTwiddle2_3_f64(vfloat64 *twiddle, int N)
{
    int k, M;

    M = (N >> 1);
    for(k = 0; k < M; k++)
        {
        twiddle[3*k] = cos((M_PI * k)/M);
        twiddle[3*k+1] = cos((M_PI * k)/M) + sin((M_PI * k)/M);
        twiddle[3*k+2] = cos((M_PI * k)/M) - sin((M_PI * k)/M);
        }
}

//
// VFFT_genTwiddle2_3_f32
//     Generate twiddle factors for Radix-2
//

void VFFT_genTwiddle2_3_f32(vfloat32 *twiddle, int N)
{
    int k, M;

    M = (N >> 1);
    for(k = 0; k < M; k++)
        {
        twiddle[3*k] = cos((M_PI * k)/M);
        twiddle[3*k+1] = cos((M_PI * k)/M) + sin((M_PI * k)/M);
        twiddle[3*k+2] = cos((M_PI * k)/M) - sin((M_PI * k)/M);
        }
}

//
// VFFT_genTwiddle2_3_q31
//     Generate twiddle factors for Radix-2
//

void VFFT_genTwiddle2_3_q31(vq31 *twiddle, int N)
{
    int k, M;

    M = (N >> 1);
    for(k = 0; k < M; k++)
        {
        twiddle[3*k] = VFFT_TO_FIX(cos((M_PI * k)/M), 30);
        twiddle[3*k+1] = VFFT_TO_FIX(cos((M_PI * k)/M) + sin((M_PI * k)/M), 30);
        twiddle[3*k+2] = VFFT_TO_FIX(cos((M_PI * k)/M) - sin((M_PI * k)/M), 30);
        }
}
