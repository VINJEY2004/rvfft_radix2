//
// Copyright VINJEY Software Systems Pvt. Ltd, All Rights Reserved.
//
// All rights reserved. Any attempt or participation in deciphering, decoding,
// reverse engineering or in any way altering the source code is strictly
// prohibited, unless the prior written consent of VINJEY is obtained.
//
// Filename         :  vt2f_fft_cmn.h
// Description      :  Different variations of Fast Fourier Transform. Common to 
//                     multiple data types (To be included from other files)
// Version Number   :  1.0
//

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                  Dummy functions to support computation of overhead                               //
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//
// VFFT_dummy_in
//     Dummy function that has same function prototype as inplace function
//

void FXN_NAME(VFFT_dummy_in, FS)(VFFT_DType *in, VFFT_DType *twiddle, vuint16 *brevTab, int brevSz, int N)
{

}

//
// VFFT_dummy_out
//     Dummy function that has same function prototype as out-of-place functions
//

void FXN_NAME(VFFT_dummy_out, FS)(VFFT_DType *in, VFFT_DType *out, VFFT_DType *twiddle, int N)
{

}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                         Inline functions for custom stages                                        //
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//
// VCFFT_dit2_out_stg0
//     DIT Stage 0 inline function
//

static INLINE void FXN_NAME(VCFFT_dit2_out_stg0, FS)(VFFT_DType *in, VFFT_DType *out, int N)
{
    VFFT_DType tre, tim, bre, bim;

    tre = in[0];                                          tim = in[1];
    bre = in[N];                                          bim = in[N + 1];

    out[0] = VFFT_scale(tre + bre, 1);                    out[1] = VFFT_scale(tim + bim, 1);
    out[N] = VFFT_scale(tre - bre, 1);                    out[N + 1] = VFFT_scale(tim - bim, 1);
}

//
// VCFFT_dit2_out_CS_stg0
//     DIT Combined Stage 0 inline function
//

static INLINE void FXN_NAME(VCFFT_dit2_out_CS_stg0, FS)(VFFT_DType *in, VFFT_DType *out, int N)
{
    VFFT_DType tre, tim, bre, bim, tre1, tim1, tre2, tim2, bre1, bim1, bre2, bim2;

    tre = in[0];                                          tim = in[1]; 
    bre = in[N];                                          bim = in[N+1];
    
    tre1 = VFFT_scale(tre + bre, 1);                      tim1 = VFFT_scale(tim + bim, 1);
    tre2 = VFFT_scale(tre - bre, 1);                      tim2 = VFFT_scale(tim - bim, 1);

    tre = in[N>>1];                                       tim = in[(N>>1)+1];
    bre = in[(N>>1)*3];                                   bim = in[((N>>1)*3)+1];
    
    bre1 = VFFT_scale(tre + bre, 1);                      bim1 = VFFT_scale(tim + bim, 1);
    bre2 = VFFT_scale(tre - bre, 1);                      bim2 = VFFT_scale(tim - bim, 1);

    out[0] = VFFT_scale(tre1 + bre1, 1);                  out[1] = VFFT_scale(tim1 + bim1, 1);
    out[N] = VFFT_scale(tre1 - bre1, 1);                  out[N+1] = VFFT_scale(tim1 - bim1, 1);

    out[N>>1] = VFFT_scale(tre2 + bim2, 1);               out[(N>>1)+1] = VFFT_scale(tim2 - bre2, 1);
    out[((N>>1)*3)] = VFFT_scale(tre2 - bim2, 1);         out[((N>>1)*3)+1] = VFFT_scale(tim2 + bre2, 1);
}

//
// VCFFT_dit2_out_stg1
//     DIT Stage 1 inline function
//

static INLINE void FXN_NAME(VCFFT_dit2_out_stg1, FS)(VFFT_DType *in, VFFT_DType *out, int N)
{
    VFFT_DType tre, tim, bre, bim;

    tre = in[0];                                          tim = in[1];
    bre = in[N/2];                                        bim = in[N/2 + 1];
    
    out[0] = VFFT_scale(tre + bre, 1);                    out[1] = VFFT_scale(tim + bim, 1);
    out[N] = VFFT_scale(tre - bre, 1);                    out[N+1] = VFFT_scale(tim - bim, 1);

    tre = in[N];                                          tim = in[N + 1];
    bre = in[3 * N / 2 + 1];                              bim = in[3 * N / 2];
    
    out[N/2] = VFFT_scale(tre + bre, 1);                  out[N/2+1] = VFFT_scale(tim - bim, 1);
    out[3*N/2] = VFFT_scale(tre - bre, 1);                out[3*N/2+1] = VFFT_scale(tim + bim, 1);
}

//
// VCFFT_dit2_in_stg0
//     DIT Stage 0 inline function
//

static INLINE void FXN_NAME(VCFFT_dit2_in_stg0, FS)(VFFT_DType *top)
{
    VFFT_DType tre, tim, bre, bim;

    tre = top[0];                                         tim = top[1];
    bre = top[2];                                         bim = top[3];

    top[0] = VFFT_scale(tre + bre, 1);                    top[1] = VFFT_scale(tim + bim, 1);
    top[2] = VFFT_scale(tre - bre, 1);                    top[3] = VFFT_scale(tim - bim, 1);
}

//
// VCFFT_dit2_in_stg1
//     DIT Stage 1 inline function
//

static INLINE void FXN_NAME(VCFFT_dit2_in_stg1, FS)(VFFT_DType *top)
{
    VFFT_DType tre, tim, bre, bim;

    tre = top[0];                                         tim = top[1];
    bre = top[4];                                         bim = top[5];
    top[0] = VFFT_scale(tre + bre, 1);                    top[1] = VFFT_scale(tim + bim, 1);
    top[4] = VFFT_scale(tre - bre, 1);                    top[5] = VFFT_scale(tim - bim, 1);

    tre = top[2];                                         tim = top[3];
    bre = top[6];                                         bim = top[7];
    top[2] = VFFT_scale(tre + bim, 1);                    top[3] = VFFT_scale(tim - bre, 1);
    top[6] = VFFT_scale(tre - bim, 1);                    top[7] = VFFT_scale(tim + bre, 1);
}

//
// VCFFT_dit2_in_stg2
//     DIT Stage 2 inline function
//

static INLINE void FXN_NAME(VCFFT_dit2_in_stg2, FS)(VFFT_DType *top)
{
    VFFT_DType tre, tim, bre, bim, re, im;

    bre = top[8];                                         bim = top[9];
    tre = top[0];                                         tim = top[1];
    top[0] = VFFT_scale(tre + bre, 1);                    top[1] = VFFT_scale(tim + bim, 1);
    top[8] = VFFT_scale(tre - bre, 1);                    top[9] = VFFT_scale(tim - bim, 1);

    bre = top[10];                                        bim = top[11];
    tre = VFFT_scale(top[2], 1);                          tim = VFFT_scale(top[3], 1);
    re = VFFT_mpy1(ISQRT2, (bre + bim));                  im = VFFT_mpy1(ISQRT2, (bim - bre));
    top[2] = tre + re;                                    top[3] = tim + im;
    top[10] = tre - re;                                   top[11] = tim - im;

    bre = top[12];                                        bim = top[13];
    tre = top[4];                                         tim = top[5];
    top[4] = VFFT_scale(tre + bim, 1);                    top[5] = VFFT_scale(tim - bre, 1);
    top[12] = VFFT_scale(tre - bim, 1);                   top[13] = VFFT_scale(tim + bre, 1);

    bre = top[14];                                        bim = top[15];
    tre = VFFT_scale(top[6], 1);                          tim = VFFT_scale(top[7], 1);
    re = VFFT_mpy1(ISQRT2, (bim - bre));                  im = VFFT_mpy1(ISQRT2, (bim + bre));
    top[6] = tre + re;                                    top[7] = tim - im;
    top[14] = tre - re;                                   top[15] = tim + im;
}

//
// VCFFT_dit2_in_cs
//     Radix-2 Decimation in Time Fast Fourier Transform Custom Stages
//

static INLINE void FXN_NAME(VCFFT_dit2_in_cs, FS)(VFFT_DType *in, vint N)
{
    vint setIdx;
    VFFT_DType *top;

    // Custom Stage 0 with trivial twiddle factors
#if VFFT_OPT_LEVEL >= 1
    top = in;
    for(setIdx = 0; setIdx < N/2; setIdx += VFFT_STG0_UROLL_CNT)
        {
        FXN_NAME(VCFFT_dit2_in_stg0, FS)(top);    top += 4;
#if VFFT_STG0_UROLL_CNT >= 2
        FXN_NAME(VCFFT_dit2_in_stg0, FS)(top);    top += 4;
#endif        
#if VFFT_STG0_UROLL_CNT >= 4
        FXN_NAME(VCFFT_dit2_in_stg0, FS)(top);    top += 4;
        FXN_NAME(VCFFT_dit2_in_stg0, FS)(top);    top += 4;
#endif        
#if VFFT_STG0_UROLL_CNT == 8
        FXN_NAME(VCFFT_dit2_in_stg0, FS)(top);    top += 4;
        FXN_NAME(VCFFT_dit2_in_stg0, FS)(top);    top += 4;
        FXN_NAME(VCFFT_dit2_in_stg0, FS)(top);    top += 4;
        FXN_NAME(VCFFT_dit2_in_stg0, FS)(top);    top += 4;
#endif
        }
#endif

    // Custom Stage 1 with trivial twiddle factors
#if VFFT_OPT_LEVEL >= 2
    top = in;

    for(setIdx = 0; setIdx < N/4; setIdx += VFFT_STG1_UROLL_CNT)
        {
        FXN_NAME(VCFFT_dit2_in_stg1, FS)(top);    top += 8;
#if VFFT_STG1_UROLL_CNT >= 2
        FXN_NAME(VCFFT_dit2_in_stg1, FS)(top);    top += 8;
#endif        
#if VFFT_STG1_UROLL_CNT >= 4
        FXN_NAME(VCFFT_dit2_in_stg1, FS)(top);    top += 8;
        FXN_NAME(VCFFT_dit2_in_stg1, FS)(top);    top += 8;
#endif        
#if VFFT_STG1_UROLL_CNT == 8
        FXN_NAME(VCFFT_dit2_in_stg1, FS)(top);    top += 8;
        FXN_NAME(VCFFT_dit2_in_stg1, FS)(top);    top += 8;
        FXN_NAME(VCFFT_dit2_in_stg1, FS)(top);    top += 8;
        FXN_NAME(VCFFT_dit2_in_stg1, FS)(top);    top += 8;
#endif
        }
#endif

    // Custom Stage 1 with trivial and semi-trivial twiddle factors
#if VFFT_OPT_LEVEL == 3
    top = in;
    for(setIdx = 0; setIdx < N/8; setIdx += VFFT_STG2_UROLL_CNT)
        {
        FXN_NAME(VCFFT_dit2_in_stg2, FS)(top);    top += 16;
#if VFFT_STG2_UROLL_CNT >= 2
        FXN_NAME(VCFFT_dit2_in_stg2, FS)(top);    top += 16;
#endif        
#if VFFT_STG2_UROLL_CNT >= 4
        FXN_NAME(VCFFT_dit2_in_stg2, FS)(top);    top += 16;
        FXN_NAME(VCFFT_dit2_in_stg2, FS)(top);    top += 16;
#endif        
#if VFFT_STG2_UROLL_CNT == 8
        FXN_NAME(VCFFT_dit2_in_stg2, FS)(top);    top += 16;
        FXN_NAME(VCFFT_dit2_in_stg2, FS)(top);    top += 16;
        FXN_NAME(VCFFT_dit2_in_stg2, FS)(top);    top += 16;
        FXN_NAME(VCFFT_dit2_in_stg2, FS)(top);    top += 16;
#endif
        }
#endif

#if VFFT_OPT_LEVEL > 3
#error "Optimization level supported is [0, 3]"
#endif
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                    Radix - 2                                                      //
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define VCFFT_DIT2_IN_STGX                                                                                           \
    bre = bottom[bfyIdx * 2];                                   bim = bottom[bfyIdx * 2 + 1];                        \
    tre = tw[0];                                                tim = tw[1];                                         \
    tmp = VFFT_mpy1(bre, tre) - VFFT_mpy1(bim, tim);            bim = VFFT_mpy1(bre, tim) + VFFT_mpy1(bim, tre);     \
    bre = tmp;                                                                                                       \
                                                                                                                     \
    tre = VFFT_scale(top[bfyIdx * 2], 1);                       tim = VFFT_scale(top[bfyIdx * 2 + 1], 1);            \
    top[bfyIdx * 2] = tre + bre;                                top[bfyIdx * 2 + 1] = tim + bim;                     \
    bottom[bfyIdx * 2] = tre - bre;                             bottom[bfyIdx * 2 + 1] = tim - bim;                  \
                                                                                                                     \
    tw += twIncr;                                                                                                    \
    bfyIdx++;
             
//
// VCFFT_dit2_in
//     Radix-2 Decimation in Time Fast Fourier Transform
//

VINJEY_CODE_SECTION(FXN_NAME(VCFFT_dit2_in, FS), ".cfftCode")
void FXN_NAME(VCFFT_dit2_in, FS)(VFFT_DType *in, VFFT_DType *twiddle, vuint16 *brevTab, int brevSz, int N)
{
    int setIdx, bfyIdx, setsCnt, bfyCnt, twIncr;
    VFFT_DType *top, *bottom, *tw, tre, tim, bre, bim, tmp;

    // Bit reversal sorting
    FXN_NAME(VFFT_bsort, FS)(in, brevTab, brevSz);

    // Custom stages
    FXN_NAME(VCFFT_dit2_in_cs, FS)(in, N);

    // Initialization
    setsCnt = N >> (1 + VFFT_OPT_LEVEL);
    bfyCnt = 1 << VFFT_OPT_LEVEL;
    twIncr = N >> VFFT_OPT_LEVEL;

    while(setsCnt)
        {
        top = in;
        bottom = in + bfyCnt * 2;

        for(setIdx = 0; setIdx < setsCnt; setIdx++)
            {
            tw = twiddle;
            for(bfyIdx = 0; bfyIdx < bfyCnt; )
                {
                VCFFT_DIT2_IN_STGX
#if VFFT_STGX_UROLL_CNT >= 2
                VCFFT_DIT2_IN_STGX
#endif        
#if VFFT_STGX_UROLL_CNT >= 4
                VCFFT_DIT2_IN_STGX
                VCFFT_DIT2_IN_STGX
#endif        
#if VFFT_STGX_UROLL_CNT == 8
                VCFFT_DIT2_IN_STGX
                VCFFT_DIT2_IN_STGX
                VCFFT_DIT2_IN_STGX
                VCFFT_DIT2_IN_STGX
#endif
                }

            top += bfyCnt * 4;
            bottom += bfyCnt * 4;
            }

        twIncr >>= 1;
        setsCnt >>= 1;
        bfyCnt <<= 1;
        }
}

//
// VCFFT_dit2_ins
//     Radix-2 Decimation in Time Fast Fourier Transform
//

VINJEY_CODE_SECTION(FXN_NAME(VCFFT_dit2_ins, FS), ".cfftCode")
void FXN_NAME(VCFFT_dit2_ins, FS)(VFFT_DType *in, VFFT_DType *twiddle, vuint16 *brevTab, int brevSz, int N)
{
    int setIdx, bfyIdx, setsCnt, bfyCnt, twIncr, incr;
    VFFT_DType *top, *bottom, *tw, twre, twim, tre, tim, bre, bim, tmp;

    // Bit reversal sorting
    FXN_NAME(VFFT_bsort, FS)(in, brevTab, brevSz);

    // Custom stages
    FXN_NAME(VCFFT_dit2_in_cs, FS)(in, N);

    // Initialization
    setsCnt = N >> (1 + VFFT_OPT_LEVEL);
    bfyCnt = 1 << VFFT_OPT_LEVEL;
    twIncr = N >> VFFT_OPT_LEVEL;

    while(setsCnt)
        {
        top = in;
        bottom = in + bfyCnt * 2;

        tw = twiddle;
        incr = bfyCnt * 4;
        for(bfyIdx = 0; bfyIdx < bfyCnt; bfyIdx++)
            {
            twre = tw[0];    twim = tw[1];
            tw += twIncr;

            for(setIdx = 0; setIdx < setsCnt; setIdx++)
                {
                bre = bottom[0];                   bim = bottom[1];
                tmp = VFFT_mpy1(bre, twre) - VFFT_mpy1(bim, twim);
                bim = VFFT_mpy1(bre, twim) + VFFT_mpy1(bim, twre);
                bre = tmp;

                tre = VFFT_scale(top[0], 1);       tim = VFFT_scale(top[1], 1);
                top[0] = tre + bre;
                top[1] = tim + bim;
                
                bottom[0] = tre - bre;
                bottom[1] = tim - bim;

                top += incr;
                bottom += incr;
                }

            top -= (N << 1) - 2;
            bottom -= (N << 1) - 2;
            }

        twIncr >>= 1;
        setsCnt >>= 1;
        bfyCnt <<= 1;
        }
}

//
// VCFFT_dit2_in3
//     Radix-2 Decimation in Time Fast Fourier Transform
//

VINJEY_CODE_SECTION(FXN_NAME(VCFFT_dit2_in3, FS), ".cfftCode")
void FXN_NAME(VCFFT_dit2_in3, FS)(VFFT_DType *in, VFFT_DType *twiddle, vuint16 *brevTab, int brevSz, int N)
{
    int setIdx, bfyIdx, setsCnt, bfyCnt, twIncr;
    VFFT_DType *top, *bottom, *tw, tre, tim, bre, bim, tmp;

    // Bit reversal sorting
    FXN_NAME(VFFT_bsort, FS)(in, brevTab, brevSz);

    // Custom stages
    FXN_NAME(VCFFT_dit2_in_cs, FS)(in, N);

    // Initialization
    setsCnt = N >> (VFFT_OPT_LEVEL + 1);
    bfyCnt = 1 << VFFT_OPT_LEVEL;
    twIncr = (3 * N) >> (VFFT_OPT_LEVEL + 1);

    while(setsCnt)
        {
        top = in;
        bottom = in + bfyCnt * 2;

        for(setIdx = 0; setIdx < setsCnt; setIdx++)
            {
            tw = twiddle;

            for(bfyIdx = 0; bfyIdx < bfyCnt; bfyIdx++)
                {
                bre = VFFT_lscale(bottom[bfyIdx * 2], 1);    bim = VFFT_lscale(bottom[bfyIdx * 2 + 1], 1);
                tre = VFFT_mpy2(tw[0], (bre - bim));
                tmp = VFFT_mpy2(tw[1], bim) + tre;
                bim = VFFT_mpy2(tw[2], bre) - tre;
                bre = tmp;

                tre = VFFT_scale(top[bfyIdx * 2], 1);        tim = VFFT_scale(top[bfyIdx * 2 + 1], 1);
                top[bfyIdx * 2] = tre + bre;
                top[bfyIdx * 2 + 1] = tim + bim;
                
                bottom[bfyIdx * 2] = tre - bre;
                bottom[bfyIdx * 2 + 1] = tim - bim;

                tw += twIncr;
                }

            top += bfyCnt * 4;
            bottom += bfyCnt * 4;
            }

        twIncr >>= 1;
        setsCnt >>= 1;
        bfyCnt <<= 1;
        }
}

//
// VCFFT_dit2_out
//     Radix-2 Decimation in Time Fast Fourier Transform
//

VINJEY_CODE_SECTION(FXN_NAME(VCFFT_dit2_out, FS), ".cfftCode")
void FXN_NAME(VCFFT_dit2_out, FS)(VFFT_DType *input, VFFT_DType *output, VFFT_DType *twiddle, int N)
{
    int setIdx, setCnt, bfyIdx, bfyCnt, twidIncr, scnt, oloc;
    VFFT_DType *in, *out, *tw, twRe, twIm, tre, tim, bre, bim, tmp;

    bfyCnt = 1;
    setCnt = N / 2;
    twidIncr = N;

    scnt = 0;
    while((1 << scnt) != N)
        scnt++;

#ifdef VFFT_COMBINE_STAGES
    int twidIncr2;
    VFFT_DType *tw1, twRe1, twIm1, twRe2, twIm2, tre1, tre2, bre1, bre2, tim1, tim2, bim1, bim2;

    twidIncr2 = N;
    oloc = 0;

    if(((scnt & 3) != 1 && (scnt & 3) != 2))
        {
        in = input;
        out = input;
        }
    else
        {
        in = input;
        out = output;
        }

    // custom stage 0
    for(setIdx = 0; setIdx < setCnt; setIdx+=2)
        {
        FXN_NAME(VCFFT_dit2_out_CS_stg0, FS)(in, out, N);   
        in  += 2; 
        out += 2;
        }
    setCnt >>= 2;
    bfyCnt <<= 2;
    twidIncr >>= 2;
    twidIncr2 >>= 3;
    oloc += 1;

    while(setCnt>1)
        {
        in = ((oloc & 1) ^ ((scnt & 3) == 1 || (scnt & 3) == 2)) ? input : output;
        out = ((oloc & 1) ^ ((scnt & 3) == 1 || (scnt & 3) == 2)) ? output : input;
        tw = tw1 = twiddle;

        for(bfyIdx = 0; bfyIdx < bfyCnt; bfyIdx++)
            {
            twRe = tw[0];               twIm = tw[1];
            twRe1 = tw1[0];             twIm1 = tw1[1];
            twRe2 = tw1[N>>1];          twIm2 = tw1[(N>>1)+1];
            tw += twidIncr;
            tw1 += twidIncr2;

            for(setIdx = 0; setIdx < setCnt; setIdx+=2)
                {
                tre = VFFT_scale(in[0], 1);                  tim = VFFT_scale(in[1], 1);
                bre = in[setCnt*2];                          bim = in[setCnt*2 + 1];

                tmp = VFFT_mpy1(bre, twRe) - VFFT_mpy1(bim, twIm);
                bim = VFFT_mpy1(bre, twIm) + VFFT_mpy1(bim, twRe);
                bre = tmp;

                tre1 = VFFT_scale(tre + bre, 1);             tim1 = VFFT_scale(tim + bim, 1);
                tre2 = VFFT_scale(tre - bre, 1);             tim2 = VFFT_scale(tim - bim, 1);
                
                tre = VFFT_scale(in[setCnt], 1);             tim = VFFT_scale(in[setCnt +1], 1);
                bre = in[setCnt*3];                          bim = in[(setCnt*3)+1];

                tmp = VFFT_mpy1(bre, twRe) - VFFT_mpy1(bim, twIm);
                bim = VFFT_mpy1(bre, twIm) + VFFT_mpy1(bim, twRe);
                bre = tmp;

                bre1 = tre + bre;               bim1 = tim + bim;
                bre2 = tre - bre;               bim2 = tim - bim;

                tmp = VFFT_mpy1(bre1, twRe1) - VFFT_mpy1(bim1, twIm1);
                bim1 = VFFT_mpy1(bre1, twIm1) + VFFT_mpy1(bim1, twRe1);
                bre1 = tmp;

                tmp = VFFT_mpy1(bre2, twRe2) - VFFT_mpy1(bim2, twIm2);
                bim2 = VFFT_mpy1(bre2, twIm2) + VFFT_mpy1(bim2, twRe2);
                bre2 = tmp;

                out[0] = tre1 + bre1;           out[1] = tim1 + bim1;
                out[N] = tre1 - bre1;           out[N + 1] = tim1 - bim1;

                out[N>>1] = tre2 + bre2;        out[(N>>1) + 1] = tim2 + bim2;
                out[(N>>1)*3] = tre2 - bre2;    out[((N>>1)*3)+ 1] = tim2 - bim2;

                out += 2;
                in  += 2;
                }

            in += setCnt * 3;
            }

        bfyCnt <<= 2;
        setCnt >>= 2;
        twidIncr >>= 2;
        twidIncr2 >>= 2;
        oloc+=1;
        }

    // Last stage
    if(setCnt == 1)
        {
        in = ((oloc & 1) ^ ((scnt & 3) == 1 || (scnt & 3) == 2)) ? input : output;
        out = ((oloc & 1) ^ ((scnt & 3) == 1 || (scnt & 3) == 2)) ? output : input;
        tw = tw1 = twiddle;

        for(bfyIdx = 0; bfyIdx < bfyCnt; bfyIdx++)
            {
            tre = VFFT_scale(in[0],1);                    tim = VFFT_scale(in[1],1);
            bre = in[setCnt * 2];                         bim = in[setCnt * 2 + 1];
            twRe = tw[0];				                  twIm = tw[1];
            in += 4;

            tmp = VFFT_mpy1(bre, twRe) - VFFT_mpy1(bim, twIm);
            bim = VFFT_mpy1(bre, twIm) + VFFT_mpy1(bim, twRe);
            bre = tmp;

            out[0] = tre + bre;             out[1] = tim + bim;
            out[N] = tre - bre;             out[N+1] = tim - bim;

            out += 2;
            tw += twidIncr;		
            }
        }
#else
    if(scnt & 1)
        {
        in = input;
        out = output;
        oloc = 0;
        }
    else
        {
        in = input;
        out = input;
        oloc = 1;            
        }

    // Custom Stage 0
    for(setIdx = 0; setIdx < setCnt; setIdx++)
        {
        FXN_NAME(VCFFT_dit2_out_stg0, FS)(in, out, N);    
        in += 2;    
        out += 2;
        }

    bfyCnt <<= 1;
    setCnt >>= 1;
    twidIncr >>= 1;

    oloc = oloc ^ 1;
    in = (oloc == 0) ? input : output;
    out = (oloc == 0) ? output : input;

    // Custom Stage 1
    for(setIdx = 0; setIdx < N/4; setIdx++)
        {
        FXN_NAME(VCFFT_dit2_out_stg1, FS)(in, out, N);
        in += 2;
        out += 2;
        }

    bfyCnt <<= 1;
    setCnt >>= 1;
    twidIncr >>= 1;
    oloc = oloc ^ 1;
    in = (oloc == 0) ? input : output;
    out = (oloc == 0) ? output : input;

    while(setCnt)
        {
        tw = twiddle;

        for(bfyIdx = 0; bfyIdx < bfyCnt; bfyIdx++)
            {
            twRe = tw[0];       twIm = tw[1];
            tw += twidIncr;

            for(setIdx = 0; setIdx < setCnt; setIdx++)
                {
                tre = VFFT_scale(in[0], 1);     tim = VFFT_scale(in[1], 1);
                bre = in[setCnt * 2];           bim = in[setCnt * 2 + 1];
                in += 2;
                
                tmp = VFFT_mpy1(bre, twRe) - VFFT_mpy1(bim, twIm);
                bim = VFFT_mpy1(bre, twIm) + VFFT_mpy1(bim, twRe);
                bre = tmp;

                out[0] = tre + bre;         out[1] = tim + bim;
                out[N] = tre - bre;         out[N+1] = tim - bim;
                out += 2;
                }

            in += setCnt * 2;
            }

        bfyCnt <<= 1;
        setCnt >>= 1;
        twidIncr >>= 1;

        oloc = oloc ^ 1;
        in = (oloc == 0) ? input : output;
        out = (oloc == 0) ? output : input;
        }
#endif        
}

