//
// Copyright VINJEY Software Systems Pvt. Ltd, All Rights Reserved.
//
// All rights reserved. Any attempt or participation in deciphering, decoding,
// reverse engineering or in any way altering the source code is strictly
// prohibited, unless the prior written consent of VINJEY is obtained.
//
// Filename         :  stest.c
// Description      :  Simple test program for testing time to frequency mapping
// Version Number   :  1.0
//

#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include <assert.h>
#include <vfft.h>
#ifdef ESPRESSIF_MCU
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#endif

//
// Compile Time Macros
//

#ifdef ESPRESSIF_MCU
// Print the accuracy parameters
// #define VERBOSE

// Print the results
// #define VERBOSE_RESULTS

// Print performance information
#define VERBOSE_PERF_INFO
#else
// Print the accuracy parameters
// #define VERBOSE

// Print the results
#define VERBOSE_RESULTS

// Print performance information
// #define VERBOSE_PERF_INFO
#endif

//
// Structures
//

// Accuracy information
typedef struct __vfft_acc_info
{
    double           st_sqnr;              // SQNR obtained for complex sinusoid
    double           rmsError;             // RMS error for random input
    double           maxError;             // Maximum error for random input
} VFFT_AInfo;

// Performance information
typedef struct __vfft_perf_info
{
    int              N;                    // Number of points
    VFFT_AInfo       f64;                  // 64-bit floating point result
    VFFT_AInfo       f32;                  // 32-bit floating point result
    VFFT_AInfo       q31;                  // q31 fixed point result
    VFFT_AInfo       q31s;                 // q31 scaling fixed point result
} VFFT_PerfInfo;

VFFT_PerfInfo VFFT_pinfo[] = {
    {    
        16,      
        {    303,    2E-14,    5E-14    },
        {    138,    4E-7,     2E-6     },    
        {    138,    3E-7,     2E-6     },
        {    140,    2E-7,     5E-7     }
    },
    {    
        32,
        {    303,    3E-14,    2E-13    },
        {    138,    6E-7,     3E-6     },
        {    138,    8E-7,     3E-6     },
        {    141,    4E-7,     2E-6     }
    },
    {    
        64,      
        {    303,    7E-14,    4E-13    },
        {    132,    7E-7,     4E-6     },
        {    138,    3E-6,     2E-5     },
        {    141,    7E-7,     4E-6     }
    },
    {    
        128,     
        {    303,    2E-13,    2E-12    },
        {    132,    1E-6,     4E-6     },
        {    128,    6E-6,     5E-5     },
        {    142,    2E-6,     9E-6     }
    },
    {    
        256,     
        {    303,    5E-13,    4E-12    },
        {    132,    2E-6,     7E-6     },
        {    117,    4E-5,     4E-4     },
        {    138,    6E-6,     4E-5     }
    },
    {    
        512,     
        {    303,    2E-12,    2E-11    },
        {    132,    3E-6,     2E-5     },
        {    110,    9E-5,     2E-3     },
        {    136,    2E-5,     8E-5     }
    },
    {    
        1024,    
        {    303,    4E-12,    4E-11    },
        {    132,    3E-6,     2E-5     },
        {    104,    3E-4,     5E-3     },
        {    134,    3E-5,     2E-4     }
    },
    {    
        2048,  
        {    318,    1E-11,    8E-11    },
        {    132,    7E-6,     3E-5     },
        {    102,    7E-4,     2E-2     },
        {    134,    3E-5,     3E-4     }
    },
    {    
        4096,    
        {    318,    3E-11,    3E-10    },    
        {    132,    7E-6,     4E-5     },
        {     90,    4E-3,     2E-1     },
        {    127,    2E-4,     2E-3     }
    },
    {    
        8192,    
        {    318,    8E-11,    8E-10    },    
        {    132,    1E-5,     6E-5     },
        {     84,    2E-2,     6E-1     },
        {    126,    3E-4,     2E-3     }
    }
};

//
// Globals - Data
//

// FFT Operation
char *VFFT_opStr[] = {
    "Complex FFT"
};

// Implementation languages
char *VFFT_ilangStr[] = {
    "C",
    "ASM"    
};

// Data format string
char *VFFT_dfmtStr[] = {
    "F64",
    "F32",
    "Q31",
    "Q31S"
};

// Method string
char *VFFT_methodStr[] = {
    "DIT",
    "DIF"
};

// Type string
char *VFFT_typeStr[] = {
    "IP Bfy",
    "IP Set",
    "IP TW3",
    "OP",
};

// Algo string
char *VFFT_algoStr[] = {
    "R2"
};

// Performance counter string
char *VFFT_pcStr[] = {
    "CPU Cycles",
    "Instruction Count",
    "Load Hazard",
    "Jump Hazard",
    "Load",
    "Store",
    "Jump",
    "Conditional Branch",
    "CBR Taken",
    "Compressed Inst"
};

// List of performance counters
VFFT_PerfCounter VFFT_pc[] = {
    VFFT_PC_CYCLE,                          // Cycles count (Measure twice, so that loss can be managed)
    VFFT_PC_CYCLE,                          // Cycles count
    VFFT_PC_INST,                           // Instructions count
    VFFT_PC_LD_HAZARD,                      // Load Hazard
    VFFT_PC_JMP_HAZARD,                     // Jump Hazard
    VFFT_PC_LOAD,                           // Load count
    VFFT_PC_STORE,                          // Store count
    VFFT_PC_JMP,                            // Jump count
    VFFT_PC_CBR,                            // Conditional branches count
    VFFT_PC_CBRT,                           // Conditional branches taken count
    VFFT_PC_CINST                           // Compressed instructions count
};

VFFT_Operation VFFT_op[] = {
    VFFT_OP_CFFT,                        // Complex FFT
};

// Implementation languages
VFFT_ILang VFFT_ilangs[] = {
    VFFT_ILANG_C,                       // Implementation language is C
    VFFT_ILANG_ASM                      // Implementation language is assembly
};

// Data formats
VFFT_DFmt VFFT_dfmts[] = {
    VFFT_DFMT_F64,                      // Double precision floating point 
    VFFT_DFMT_F32,                      // Single precision floating point FFT
    VFFT_DFMT_Q31,                      // Unscaled FFT
    VFFT_DFMT_Q31S                      // Scaled FFT
};

// Methods
VFFT_Method VFFT_methods[] = {
    VFFT_METHOD_DIT,                    // Decimation in time
};

// Implementation types
VFFT_Type VFFT_types[] = {
     VFFT_TYPE_IP_BFY,                   // Inplace implementation with butterfly inner loop
    // VFFT_TYPE_IP_SET,                   // Inplace implementation with set inner loop
    //VFFT_TYPE_IP_TW3,                   // Inplace implementation with 3 multiplication twiddle
    // VFFT_TYPE_OP_OUT                    // Out-of-place implementation 
};

VFFT_Algo VFFT_algos[] = {
    VFFT_ALGO_R2,                       // Radix-2 implementation
};

// Lookup table for bit reversal
vuint16 bitRev[VFFT_MAX_BREV_SIZE/2];

//
// Size of the twiddle factors is followinf for different algorithms and types
//
// Algorithm   Type      Array Size                    Array Size in N
// Radix-2     <> TW3    VFFT_MAX_FFT_SIZE             (N)
// Radix-2     TW3       3 * VFFT_MAX_FFT_SIZE/2       (1.5N)
//
// So, for simplicity, we allocate 3N, which should be sufficient for any combination
//

// Twiddle factors for f64
vfloat64 tw_f64[3 * VFFT_MAX_FFT_SIZE];
vfloat32 tw_f32[3 * VFFT_MAX_FFT_SIZE];
vq31 tw_q31[3 * VFFT_MAX_FFT_SIZE];

// Input/Output buffers
vfloat64 fft_in_f64[2 * VFFT_MAX_FFT_SIZE], fft_out_f64[2 * VFFT_MAX_FFT_SIZE];
vfloat32 fft_in_f32[2 * VFFT_MAX_FFT_SIZE], fft_out_f32[2 * VFFT_MAX_FFT_SIZE];
vq31 fft_in_q31[2 * VFFT_MAX_FFT_SIZE], fft_out_q31[2 * VFFT_MAX_FFT_SIZE];
vfloat64 fft_rout_f64[2 * VFFT_MAX_FFT_SIZE];

VFFT_FxnMap fxnMap[] = {
    //   Operation         Data Format       Algorithm             Method              Type                 language           Function
    {    VFFT_OP_CFFT,     VFFT_DFMT_F64,    VFFT_ALGO_R2,         VFFT_METHOD_DIT,    VFFT_TYPE_IP_BFY,    VFFT_ILANG_C,      VCFFT_dit2_in_f64         },
#if PLATFORM == PLATFORM_RV && (RV_ISA == RV_ISA_64G || RV_ISA == RV_ISA_32G)
    {    VFFT_OP_CFFT,     VFFT_DFMT_F64,    VFFT_ALGO_R2,         VFFT_METHOD_DIT,    VFFT_TYPE_IP_BFY,    VFFT_ILANG_ASM,    VCFFT_dit2_in_f64_asm     },
#endif
    {    VFFT_OP_CFFT,     VFFT_DFMT_F64,    VFFT_ALGO_R2,         VFFT_METHOD_DIT,    VFFT_TYPE_IP_SET,    VFFT_ILANG_C,      VCFFT_dit2_ins_f64        },
    {    VFFT_OP_CFFT,     VFFT_DFMT_F64,    VFFT_ALGO_R2,         VFFT_METHOD_DIT,    VFFT_TYPE_IP_TW3,    VFFT_ILANG_C,      VCFFT_dit2_in3_f64        },
    {    VFFT_OP_CFFT,     VFFT_DFMT_F64,    VFFT_ALGO_R2,         VFFT_METHOD_DIT,    VFFT_TYPE_OP_OUT,    VFFT_ILANG_C,      VCFFT_dit2_out_f64        },

    {    VFFT_OP_CFFT,     VFFT_DFMT_F32,    VFFT_ALGO_R2,         VFFT_METHOD_DIT,    VFFT_TYPE_IP_BFY,    VFFT_ILANG_C,      VCFFT_dit2_in_f32             },
#if PLATFORM == PLATFORM_RV
#if (RV_ISA == RV_ISA_64G || RV_ISA == RV_ISA_32G)
    {    VFFT_OP_CFFT,     VFFT_DFMT_F32,    VFFT_ALGO_R2,         VFFT_METHOD_DIT,    VFFT_TYPE_IP_BFY,    VFFT_ILANG_ASM,    VCFFT_dit2_in_f32_asm         },
#endif
#endif
    {    VFFT_OP_CFFT,     VFFT_DFMT_F32,    VFFT_ALGO_R2,         VFFT_METHOD_DIT,    VFFT_TYPE_IP_SET,    VFFT_ILANG_C,      VCFFT_dit2_ins_f32            },
    {    VFFT_OP_CFFT,     VFFT_DFMT_F32,    VFFT_ALGO_R2,         VFFT_METHOD_DIT,    VFFT_TYPE_IP_TW3,    VFFT_ILANG_C,      VCFFT_dit2_in3_f32            },
    {    VFFT_OP_CFFT,     VFFT_DFMT_F32,    VFFT_ALGO_R2,         VFFT_METHOD_DIT,    VFFT_TYPE_OP_OUT,    VFFT_ILANG_C,      VCFFT_dit2_out_f32            },

    {    VFFT_OP_CFFT,     VFFT_DFMT_Q31,    VFFT_ALGO_R2,         VFFT_METHOD_DIT,    VFFT_TYPE_IP_BFY,    VFFT_ILANG_C,      VCFFT_dit2_in_q31             },
#if PLATFORM == PLATFORM_RV
    {    VFFT_OP_CFFT,     VFFT_DFMT_Q31,    VFFT_ALGO_R2,         VFFT_METHOD_DIT,    VFFT_TYPE_IP_BFY,    VFFT_ILANG_ASM,    VCFFT_dit2_in_q31_asm         },
#endif
    {    VFFT_OP_CFFT,     VFFT_DFMT_Q31,    VFFT_ALGO_R2,         VFFT_METHOD_DIT,    VFFT_TYPE_IP_SET,    VFFT_ILANG_C,      VCFFT_dit2_ins_q31            },
    {    VFFT_OP_CFFT,     VFFT_DFMT_Q31,    VFFT_ALGO_R2,         VFFT_METHOD_DIT,    VFFT_TYPE_IP_TW3,    VFFT_ILANG_C,      VCFFT_dit2_in3_q31            },
    {    VFFT_OP_CFFT,     VFFT_DFMT_Q31,    VFFT_ALGO_R2,         VFFT_METHOD_DIT,    VFFT_TYPE_OP_OUT,    VFFT_ILANG_C,      VCFFT_dit2_out_q31            },

    {    VFFT_OP_CFFT,     VFFT_DFMT_Q31S,   VFFT_ALGO_R2,         VFFT_METHOD_DIT,    VFFT_TYPE_IP_BFY,    VFFT_ILANG_C,      VCFFT_dit2_in_q31s             },
#if PLATFORM == PLATFORM_RV
    {    VFFT_OP_CFFT,     VFFT_DFMT_Q31S,   VFFT_ALGO_R2,         VFFT_METHOD_DIT,    VFFT_TYPE_IP_BFY,    VFFT_ILANG_ASM,    VCFFT_dit2_in_q31s_asm         },
#endif
    {    VFFT_OP_CFFT,     VFFT_DFMT_Q31S,   VFFT_ALGO_R2,         VFFT_METHOD_DIT,    VFFT_TYPE_IP_SET,    VFFT_ILANG_C,      VCFFT_dit2_ins_q31s            },
    {    VFFT_OP_CFFT,     VFFT_DFMT_Q31S,   VFFT_ALGO_R2,         VFFT_METHOD_DIT,    VFFT_TYPE_IP_TW3,    VFFT_ILANG_C,      VCFFT_dit2_in3_q31s            },
    {    VFFT_OP_CFFT,     VFFT_DFMT_Q31S,   VFFT_ALGO_R2,         VFFT_METHOD_DIT,    VFFT_TYPE_OP_OUT,    VFFT_ILANG_C,      VCFFT_dit2_out_q31s            },
};

//
// VFFT_cdft
//     Complex input DFT used for computation of reference output
//

void VFFT_cdft(vfloat64 *in, vfloat64 *out, int N)
{
    int k, n;
    vfloat64 inReal, inImag, outReal, outImag, twidReal, twidImag;

    for(k = 0; k < N; k++)
        {
        outReal = 0;
        outImag = 0;

        for(n = 0; n < N; n++)
            {
            twidReal = cos((2 * M_PI * k * n) / N);
            twidImag = -sin((2 * M_PI * k * n) / N);

            inReal = in[2*n];
            inImag = in[2*n+1];
            
            outReal += (inReal * twidReal) - (twidImag * inImag);
            outImag += (inReal * twidImag) + (inImag * twidReal);
            }

        out[2*k] = outReal;
        out[2*k+1] = outImag;
#ifdef ESPRESSIF_MCU        
        vTaskDelay(1);
#endif        
        }
}

//
// VFFT_genRefOutput
//     Generate reference output
//

void VFFT_genRefOutput(VFFT_DFmt dfmt, VFFT_Operation op, int qi, vint N)
{
    vint i;

    switch(dfmt)
        {
        case VFFT_DFMT_F64:
            break;
        case VFFT_DFMT_F32:
            for(i = 0; i < 2 * N; i++)
                fft_in_f64[i] = fft_in_f32[i];
            break;
        case VFFT_DFMT_Q31:
            for(i = 0; i < 2 * N; i++)
                fft_in_f64[i] = fft_in_q31[i] * pow(2, -qi);
            break;
        case VFFT_DFMT_Q31S:
            for(i = 0; i < 2 * N; i++)
                fft_in_f64[i] = fft_in_q31[i] * pow(2, -qi);
            break;
        }

    if(op == VFFT_OP_CFFT)
        VFFT_cdft(fft_in_f64, fft_rout_f64, N);
    else
        assert(0);
}

//
// VFFT_genTwiddle
//     Generate twiddle factors for use with FFT
//

void VFFT_genTwiddle(VFFT_DFmt dfmt, VFFT_Type type, VFFT_Algo algo, int N)
{
    switch(dfmt)
        {
        case VFFT_DFMT_Q31:
        case VFFT_DFMT_Q31S:
            if(algo == VFFT_ALGO_R2)
                {
                if(type != VFFT_TYPE_IP_TW3)
                    VFFT_genTwiddle2_q31(tw_q31, N);
                else
                    VFFT_genTwiddle2_3_q31(tw_q31, N);
                }
            else
                assert(0);
            break;
        case VFFT_DFMT_F32:
            if(algo == VFFT_ALGO_R2)
                {
                if(type != VFFT_TYPE_IP_TW3)
                    VFFT_genTwiddle2_f32(tw_f32, N);
                else
                    VFFT_genTwiddle2_3_f32(tw_f32, N);
                }
            else
                assert(0);
            break;
        case VFFT_DFMT_F64:
            if(algo == VFFT_ALGO_R2)
                {
                if(type != VFFT_TYPE_IP_TW3)
                    VFFT_genTwiddle2_f64(tw_f64, N);
                else
                    VFFT_genTwiddle2_3_f64(tw_f64, N);
                }
            else
                assert(0);
            break;
        default:
            assert(0);
        }
}

//
// VFFT_getFracBits
//     Get number of fractional bits
//

void VFFT_getFracBits(VFFT_DFmt dfmt, int N, int *qi, int *qo)
{
    int fbits;

    fbits = 31;

    //
    // Additional scaling required (1 + sqrt(2))^ilog2(n)
    // (n <= 128 ==> 2, 128 < n <= 2048 ==> 3, 2048 < n <= 8192 ==> 4)
    // We also leave one spare bit to avoid overflow
    //
    
    if(N <= 128)
        *qi = fbits - 1 - 2;
    else if(N <= 2048)
        *qi = fbits - 1 - 3;
    else
        *qi = fbits - 1 - 4;

    if(dfmt == VFFT_DFMT_Q31)
        {
        *qi = *qi - VFFT_ilog2(N);
        *qo = *qi;
        }
    else
        {
        *qo = *qi - VFFT_ilog2(N);
        }
}

//
// VFFT_getInput
//     Generate input used for testing
//

void VFFT_getInput(VFFT_DFmt dfmt, VFFT_Operation op, int N, int qi, vcq31 *d32, vcfloat32 *df32, vcfloat64 *df64)
{
    int n;

    if(op == VFFT_OP_CFFT)
        {
        if(dfmt == VFFT_DFMT_Q31 || dfmt == VFFT_DFMT_Q31S)
            {
            for(n = 0; n < N; n++)
                {
                d32[n].re = VFFT_TO_FIX(cos((2 * M_PI * n)/N), qi);
                d32[n].im = op == VFFT_OP_CFFT ? VFFT_TO_FIX(sin((2 * M_PI * n)/N), qi) : VFFT_TO_FIX(-sin((2 * M_PI * n)/N), qi);
                }
            }
        else if(dfmt == VFFT_DFMT_F32)
            {
            for(n = 0; n < N; n++)
                {
                df32[n].re = cos((2 * M_PI * n)/N);
                df32[n].im = op == VFFT_OP_CFFT ? sin((2 * M_PI * n)/N) : -sin((2 * M_PI * n)/N);
                }
            }
        else if(dfmt == VFFT_DFMT_F64)
            {
            for(n = 0; n < N; n++)
                {
                df64[n].re = cos((2 * M_PI * n)/N);
                df64[n].im = op == VFFT_OP_CFFT ? sin((2 * M_PI * n)/N) : -sin((2 * M_PI * n)/N);
                }
            }
        else
            assert(0);
        }
    else
        assert(0);
}

//
// VFFT_getRandomInput
//     Generate input used for testing
//

void VFFT_getRandomInput(VFFT_DFmt dfmt, int N, int qi, vcq31 *d32, vcfloat32 *df32, vcfloat64 *df64)
{
    int n;
    vfloat64 amax, aval;

    // Get input and normalize
    for(n = 0; n < N; n++)
        {
        df64[n].re = ((vfloat64)2 * rand())/RAND_MAX - 1.0;
        df64[n].im = ((vfloat64)2 * rand())/RAND_MAX - 1.0;
        }
    amax = 0;
    for(n = 0; n < N; n++)
        {
        aval = fabs(df64[n].re);
        amax = aval > amax ? aval : amax;
        aval = fabs(df64[n].im);
        amax = aval > amax ? aval : amax;
        }
    for(n = 0; n < N; n++)
        {
        df64[n].re /= amax;
        df64[n].im /= amax;
        }

    if(dfmt == VFFT_DFMT_Q31 || dfmt == VFFT_DFMT_Q31S)
        {

        for(n = 0; n < N; n++)
            {
            d32[n].re = VFFT_TO_FIX(df64[n].re, qi);
            d32[n].im = VFFT_TO_FIX(df64[n].im, qi);
            }
        }
    else if(dfmt == VFFT_DFMT_F32)
        {
        for(n = 0; n < N; n++)
            {
            df32[n].re = df64[n].re;
            df32[n].im = df64[n].im;
            }
        }
    else if(dfmt == VFFT_DFMT_F64)
        {
        }
    else
        assert(0);
}

#ifdef ESPRESSIF_MCU
vuint32 VFFT_pcOverhead[VFFT_PC_CNT][4][2];

//
// VFFT_computeOverhead
//     Compute the overhead for different performance counters
//

void VFFT_computeOverhead()
{
    int pcnt, brevSz;
    VFFT_PerfCounter pc;

    brevSz = 0;
    for(pc = 0; pc < VFFT_PC_CNT; pc++)
        {
        VT2F_E_RV_PCNT_start(pc);
        VFFT_dummy_in_f64(fft_in_f64, tw_f64, bitRev, brevSz, 1024);
        pcnt = VT2F_E_RV_PCNT_stop(pc);
        VFFT_pcOverhead[pc][VFFT_DFMT_F64][0] = pcnt;

        VT2F_E_RV_PCNT_start(pc);
        VFFT_dummy_out_f64(fft_in_f64, fft_out_f64, tw_f64, 1024);
        pcnt = VT2F_E_RV_PCNT_stop(pc);
        VFFT_pcOverhead[pc][VFFT_DFMT_F64][1] = pcnt;

        VT2F_E_RV_PCNT_start(pc);
        VFFT_dummy_in_f32(fft_in_f32, tw_f32, bitRev, brevSz, 1024);
        pcnt = VT2F_E_RV_PCNT_stop(pc);
        VFFT_pcOverhead[pc][VFFT_DFMT_F64][0] = pcnt;

        VT2F_E_RV_PCNT_start(pc);
        VFFT_dummy_out_f32(fft_in_f32, fft_out_f32, tw_f32, 1024);
        pcnt = VT2F_E_RV_PCNT_stop(pc);
        VFFT_pcOverhead[pc][VFFT_DFMT_F32][1] = pcnt;

        VT2F_E_RV_PCNT_start(pc);
        VFFT_dummy_in_i32(fft_in_q31, tw_q31, bitRev, brevSz, 1024);
        pcnt = VT2F_E_RV_PCNT_stop(pc);
        VFFT_pcOverhead[pc][VFFT_DFMT_Q31][0] = pcnt;
        VFFT_pcOverhead[pc][VFFT_DFMT_Q31S][0] = pcnt;

        VT2F_E_RV_PCNT_start(pc);
        VFFT_dummy_out_i32(fft_in_q31, fft_out_q31, tw_q31, 1024);
        pcnt = VT2F_E_RV_PCNT_stop(pc);
        VFFT_pcOverhead[pc][VFFT_DFMT_Q31][1] = pcnt;
        VFFT_pcOverhead[pc][VFFT_DFMT_Q31S][1] = pcnt;
        }
}
#endif

//
// VFFT_apply
//     FFT apply helper function
//

void VFFT_apply(vint pc_i, int op_i, int dfmt_i, int algo_i, int method_i, int type_i, int ilang_i, vint brevSz, int N)
{
    int idx, pcnt;
    VFFT_ipFxn_f64 ifxn_f64;
    VFFT_opFxn_f64 ofxn_f64;
    VFFT_ipFxn_f32 ifxn_f32;
    VFFT_opFxn_f32 ofxn_f32;
    VFFT_ipFxn_i32 ifxn_i32;
    VFFT_opFxn_i32 ofxn_i32;
    VFFT_PerfCounter pc;
    VFFT_Operation op;
    VFFT_DFmt dfmt;
    VFFT_Algo algo;
    VFFT_Method method;
    VFFT_Type type;
    VFFT_ILang ilang;

    pc = VFFT_pc[pc_i];
    op = VFFT_op[op_i];
    dfmt = VFFT_dfmts[dfmt_i];
    algo = VFFT_algos[algo_i];
    method = VFFT_methods[method_i];
    type = VFFT_types[type_i];
    ilang = VFFT_ilangs[ilang_i];

    for(idx = 0; idx < lengthof(fxnMap); idx++)
        {
        if(fxnMap[idx].oper == op && fxnMap[idx].dfmt == dfmt && 
            fxnMap[idx].algo == algo && fxnMap[idx].method == method && 
            fxnMap[idx].type == type && fxnMap[idx].ilang == ilang)
            break;
        }

    assert(idx != lengthof(fxnMap));
    
    pcnt = 0;
    switch(dfmt)
        {
        case VFFT_DFMT_F64:
            if(fxnMap[idx].type == VFFT_TYPE_OP_OUT)
                {
                // Out of place operation
                ofxn_f64 = fxnMap[idx].fxn;
#ifdef ESPRESSIF_MCU
                VT2F_E_RV_PCNT_start(pc);
#endif                
                ofxn_f64(fft_in_f64, fft_out_f64, tw_f64, N);
#ifdef ESPRESSIF_MCU
                pcnt = VT2F_E_RV_PCNT_stop();
                pcnt -= VFFT_pcOverhead[pc][dfmt][1];
#endif                
                memcpy(fft_in_f64, fft_out_f64, 2 * sizeof(vfloat64) * N);
                }
            else
                {
                // Inplace operation
                ifxn_f64 = fxnMap[idx].fxn;
#ifdef ESPRESSIF_MCU
                VT2F_E_RV_PCNT_start(pc);
#endif                
                ifxn_f64(fft_in_f64, tw_f64, bitRev, brevSz, N);
#ifdef ESPRESSIF_MCU
                pcnt = VT2F_E_RV_PCNT_stop();
                pcnt -= VFFT_pcOverhead[pc][dfmt][0];
#endif                
                }
            break;
        case VFFT_DFMT_F32:
            if(fxnMap[idx].type == VFFT_TYPE_OP_OUT)
                {
                // Out of place operation
                ofxn_f32 = fxnMap[idx].fxn;
#ifdef ESPRESSIF_MCU
                VT2F_E_RV_PCNT_start(pc);
#endif                
                ofxn_f32(fft_in_f32, fft_out_f32, tw_f32, N);
#ifdef ESPRESSIF_MCU
                pcnt = VT2F_E_RV_PCNT_stop();
                pcnt -= VFFT_pcOverhead[pc][dfmt][1];
#endif
                memcpy(fft_in_f32, fft_out_f32, 2 * sizeof(vfloat32) * N);
                }
            else
                {
                // Inplace operation
                ifxn_f32 = fxnMap[idx].fxn;
#ifdef ESPRESSIF_MCU
                VT2F_E_RV_PCNT_start(pc);
#endif                
                ifxn_f32(fft_in_f32, tw_f32, bitRev, brevSz, N);
#ifdef ESPRESSIF_MCU
                pcnt = VT2F_E_RV_PCNT_stop();
                pcnt -= VFFT_pcOverhead[pc][dfmt][0];
#endif                
                }
            break;
        case VFFT_DFMT_Q31:
        case VFFT_DFMT_Q31S:
            if(fxnMap[idx].type == VFFT_TYPE_OP_OUT)
                {
                // Out of place operation
                ofxn_i32 = fxnMap[idx].fxn;
#ifdef ESPRESSIF_MCU
                VT2F_E_RV_PCNT_start(pc);
#endif                
                ofxn_i32(fft_in_q31, fft_out_q31, tw_q31, N);
#ifdef ESPRESSIF_MCU
                pcnt = VT2F_E_RV_PCNT_stop();
                pcnt -= VFFT_pcOverhead[pc][dfmt][1];
#endif                
                memcpy(fft_in_q31, fft_out_q31, 2 * sizeof(vq31) * N);
                }
            else
                {
                // Inplace operation
                ifxn_i32 = fxnMap[idx].fxn;
#ifdef ESPRESSIF_MCU
                VT2F_E_RV_PCNT_start(pc);
#endif                
                ifxn_i32(fft_in_q31, tw_q31, bitRev, brevSz, N);
#ifdef ESPRESSIF_MCU
                pcnt = VT2F_E_RV_PCNT_stop();
                pcnt -= VFFT_pcOverhead[pc][dfmt][0];
#endif                
                }
            break;
        }

#ifdef VERBOSE_PERF_INFO
    printf("%d,%s,%s,%s,%s,%s,%s,%d\n", N, VFFT_ilangStr[ilang], VFFT_dfmtStr[dfmt],
                                        VFFT_algoStr[algo], VFFT_methodStr[method], VFFT_typeStr[type], VFFT_pcStr[pc], pcnt);
#endif

#ifdef ESPRESSIF_MCU        
    vTaskDelay(1);
#endif    
}

//
// VFFT_getSqnr_cf32
//     Compute SQNR for cf32
//

vfloat32 VFFT_getSqnr_cf32(vcfloat32 *df32, int N)
{
    int n;
    vfloat32 maxError;

    maxError = 0;
    for(n = 0; n < N; n++)
        {
        if(n == 1)
            {
            if(fabs(df32[n].re - N) > maxError)
                maxError = fabs(df32[n].re - N);
            }
        else
            {
            if(fabs(df32[n].re) > maxError)
                maxError = fabs(df32[n].re);
            }
        if(fabs(df32[n].im) > maxError)
            maxError = fabs(df32[n].im);
        }

    return 20 * log10(N/maxError);
}

//
// VFFT_getSqnr_cf64
//     Compute SQNR for cf64
//

vfloat64 VFFT_getSqnr_cf64(vcfloat64 *df64, int N)
{
    int n;
    vfloat64 maxError;

    maxError = 0;
    for(n = 0; n < N; n++)
        {
        if(n == 1)
            {
            if(fabs(df64[n].re - N) > maxError)
                maxError = fabs(df64[n].re - N);
            }
        else
            {
            if(fabs(df64[n].re) > maxError)
                maxError = fabs(df64[n].re);
            }
        if(fabs(df64[n].im) > maxError)
            maxError = fabs(df64[n].im);
        }

    return 20 * log10(N/maxError);
}

//
// VFFT_getSqnr_cq31
//     Compute SQNR for cq31
//

vfloat64 VFFT_getSqnr_cq31(vcq31 *d32, int N, int qo)
{
    int n;
    vfloat64 maxError;
    vfloat64 sre, sim;

    maxError = 0;
    for(n = 0; n < N; n++)
        {
        sre = d32[n].re/powf(2, qo);
        sim = d32[n].im/powf(2, qo);
        if(n == 1)
            {
            if(fabs(sre - N) > maxError)
                maxError = fabs(sre - N);
            }
        else
            {
            if(fabs(sre) > maxError)
                maxError = fabs(sre);
            }
        if(fabs(sim) > maxError)
            maxError = fabs(sim);
        }

    return 20 * log10f(N/maxError);
}

//
// VFFT_chkOutput
//     Check the output
//

vint VFFT_chkOutput(VFFT_DFmt dfmt, VFFT_Operation op, int N, int qo, vcq31 *d32, vcfloat32 *df32, vcfloat64 *df64)
{
    int res;
    float e_sqnr, a_sqnr;

    res = 0;
    if(dfmt == VFFT_DFMT_Q31)
        {
#ifdef VERBOSE
        printf("Q31: N = %d, sqnr = %f(%f)\n", N, VFFT_getSqnr_cq31(d32, N, qo), VFFT_pinfo[VFFT_ilog2(N) - 4].q31.st_sqnr);
#endif        
        assert(VFFT_pinfo[VFFT_ilog2(N) - 4].q31.st_sqnr != 0);
        a_sqnr = VFFT_getSqnr_cq31(d32, N, qo);
        e_sqnr = VFFT_pinfo[VFFT_ilog2(N) - 4].q31.st_sqnr;
        }
    else if(dfmt == VFFT_DFMT_Q31S)
        {
#ifdef VERBOSE
        printf("Q31S, N = %d, sqnr = %f(%f)\n", N, VFFT_getSqnr_cq31(d32, N, qo), VFFT_pinfo[VFFT_ilog2(N) - 4].q31s.st_sqnr);
#endif        
        assert(VFFT_pinfo[VFFT_ilog2(N) - 4].q31s.st_sqnr != 0);
        a_sqnr = VFFT_getSqnr_cq31(d32, N, qo);
        e_sqnr = VFFT_pinfo[VFFT_ilog2(N) - 4].q31s.st_sqnr;
        }
    else if(dfmt == VFFT_DFMT_F32)
        {
#ifdef VERBOSE
        printf("F32 N = %d, sqnr = %f(%f)\n", N, VFFT_getSqnr_cf32(df32, N), VFFT_pinfo[VFFT_ilog2(N) - 4].f32.st_sqnr);
#endif        
        assert(VFFT_pinfo[VFFT_ilog2(N) - 4].f32.st_sqnr != 0);
        a_sqnr = VFFT_getSqnr_cf32(df32, N);
        e_sqnr = VFFT_pinfo[VFFT_ilog2(N) - 4].f32.st_sqnr;
        }
    else if(dfmt == VFFT_DFMT_F64)
        {
#ifdef VERBOSE
        printf("F64 N = %d, sqnr = %f(%f)\n", N, VFFT_getSqnr_cf64(df64, N), VFFT_pinfo[VFFT_ilog2(N) - 4].f64.st_sqnr);
#endif        
        assert(VFFT_pinfo[VFFT_ilog2(N) - 4].f64.st_sqnr != 0);
        a_sqnr = VFFT_getSqnr_cf64(df64, N);
        e_sqnr = VFFT_pinfo[VFFT_ilog2(N) - 4].f64.st_sqnr;
        }
    else
        assert(0);       

    if(a_sqnr < e_sqnr)
        {
        res = 1;
        printf("dfmt = %d, N = %d, e_sqnr = %f, a_sqnr = %f\n", dfmt, N, e_sqnr, a_sqnr);
        }
    else
        res = 0;

    return res;
}

//
// VFFT_chkRandomOutput
//     Check the output
//

vint VFFT_chkRandomOutput(VFFT_DFmt dfmt, VFFT_Operation op, int N, int qo, vcq31 *d32, vcfloat32 *df32, vcfloat64 *df64)
{
    int i, res;
    vfloat64 a_rms, e_rms, a_max, e_max;

    res = 0;
    a_rms = 0;
    a_max = 0;
    if(dfmt == VFFT_DFMT_Q31)
        {
        for(i = 0; i < 2 * N; i++)
            fft_in_f64[i] = fft_in_q31[i] * pow(2, -qo);

        for(i = 0; i < 2 * N; i++)
            {
            a_rms += (fft_in_f64[i] - fft_rout_f64[i]) * (fft_in_f64[i] - fft_rout_f64[i]);
            if(fabs(fft_in_f64[i] - fft_rout_f64[i]) > a_max)
                a_max = fabs(fft_in_f64[i] - fft_rout_f64[i]);
            }
        a_rms = sqrt(a_rms/(2 * N));
        e_rms = VFFT_pinfo[VFFT_ilog2(N) - 4].q31.rmsError;
        e_max = VFFT_pinfo[VFFT_ilog2(N) - 4].q31.maxError;
#ifdef VERBOSE
        printf("dfmt = %d, N = %d, a_rms = %e, a_max = %e\n", dfmt, N, a_rms, a_max);
#endif
        }
    else if(dfmt == VFFT_DFMT_Q31S)
        {
        for(i = 0; i < 2 * N; i++)
            fft_in_f64[i] = fft_in_q31[i] * pow(2, -qo);

        for(i = 0; i < 2 * N; i++)
            {
            a_rms += (fft_in_f64[i] - fft_rout_f64[i]) * (fft_in_f64[i] - fft_rout_f64[i]);
            if(fabs(fft_in_f64[i] - fft_rout_f64[i]) > a_max)
                a_max = fabs(fft_in_f64[i] - fft_rout_f64[i]);
            }
        a_rms = sqrt(a_rms/(2 * N));
        e_rms = VFFT_pinfo[VFFT_ilog2(N) - 4].q31s.rmsError;
        e_max = VFFT_pinfo[VFFT_ilog2(N) - 4].q31s.maxError;
#ifdef VERBOSE
        printf("dfmt = %d, N = %d, a_rms = %e, a_max = %e\n", dfmt, N, a_rms, a_max);
#endif
        }
    else if(dfmt == VFFT_DFMT_F32)
        {
        for(i = 0; i < 2 * N; i++)
            {
            a_rms += (fft_in_f32[i] - fft_rout_f64[i]) * (fft_in_f32[i] - fft_rout_f64[i]);
            if(fabs(fft_in_f32[i] - fft_rout_f64[i]) > a_max)
                a_max = fabs(fft_in_f32[i] - fft_rout_f64[i]);
            }
        a_rms = sqrt(a_rms/(2 * N));
        e_rms = VFFT_pinfo[VFFT_ilog2(N) - 4].f32.rmsError;
        e_max = VFFT_pinfo[VFFT_ilog2(N) - 4].f32.maxError;
#ifdef VERBOSE
        printf("dfmt = %d, N = %d, a_rms = %e, a_max = %e\n", dfmt, N, a_rms, a_max);
#endif
        }
    else if(dfmt == VFFT_DFMT_F64)
        {
        for(i = 0; i < 2 * N; i++)
            {
            a_rms += (fft_in_f64[i] - fft_rout_f64[i]) * (fft_in_f64[i] - fft_rout_f64[i]);
            if(fabs(fft_in_f64[i] - fft_rout_f64[i]) > a_max)
                a_max = fabs(fft_in_f64[i] - fft_rout_f64[i]);
            }
        a_rms = sqrt(a_rms/(2 * N));
        e_rms = VFFT_pinfo[VFFT_ilog2(N) - 4].f64.rmsError;
        e_max = VFFT_pinfo[VFFT_ilog2(N) - 4].f64.maxError;
#ifdef VERBOSE
        printf("dfmt = %d, N = %d, a_rms = %e, a_max = %e\n", dfmt, N, a_rms, a_max);
#endif
        }
    else
        assert(0);       

    if(a_rms > e_rms)
        printf("Failed:: dfmt = %d  N = %d  a_rms = %e, e_rms = %e\n", dfmt, N, a_rms, e_rms);
    if(a_max > e_max)
        printf("Failed:: dfmt = %d  N = %d  a_max = %e, e_max = %e\n", dfmt, N, a_max, e_max);
    if(a_rms > e_rms || a_max > e_max)
        res = 1;

    return res;
}

//
// VFFT_isAssemblyAvailable
//     Assembly implementation availablility
//

vint VFFT_isAssemblyAvailable(VFFT_DFmt dfmt, VFFT_Method method, VFFT_Type type, VFFT_Algo algo, VFFT_Operation op)
{
#if PLATFORM == PLATFORM_PC
    return 0;
#endif

#if PLATFORM == PLATFORM_RV
    if(method == VFFT_METHOD_DIT && type == VFFT_TYPE_IP_BFY && algo == VFFT_ALGO_R2 )
        {
#if RV_ISA == RV_ISA_64G || RV_ISA == RV_ISA_32G
        return 1;
#elif RV_ISA == RV_ISA_64I || RV_ISA == RV_ISA_32I
        if(dfmt == VFFT_DFMT_F64 || dfmt == VFFT_DFMT_F32)
            return 0;
        else
            return 1;
#else
#error "Invalid ISA"
#endif
        }
    else
        return 0;
#endif
}

//
// main
//     Entry point
//

#ifdef ESPRESSIF_MCU
int vmain()
#else
int main()
#endif
{
    vint brevSz, N, qi, qo, res, ip, pc;
    vint dfmt, method, type, algo, lang, ires, op;

    res = 0;
#ifdef ESPRESSIF_MCU
    VFFT_computeOverhead();
    for(pc = 0; pc < lengthof(VFFT_pc); pc++)
#else
    pc = 0;
#endif
        {
        for(op = 0; op < lengthof(VFFT_op); op++)
            {
#ifdef ESPRESSIF_MCU
            ip = 0;
#else
            for(ip = 0; ip < 2; ip++)
#endif
                {
                for(lang = 0; lang < lengthof(VFFT_ilangs); lang++)
                    {
                    for(dfmt = 0; dfmt < lengthof(VFFT_dfmts); dfmt++)
                        {
                        for(algo = 0; algo < lengthof(VFFT_algos); algo++)
                            {
                            for(N = VFFT_MIN_FFT_SIZE; N <= VFFT_MAX_FFT_SIZE; N = N * 2)
                                {

                                brevSz = VFFT_genBitRevTab(bitRev, N);

                                for(method = 0; method < lengthof(VFFT_methods); method++)
                                    {
                                    for(type = 0; type < lengthof(VFFT_types); type++)
                                        {
                                        if(VFFT_ilangs[lang] == VFFT_ILANG_ASM)
                                            {
                                            if(VFFT_isAssemblyAvailable(VFFT_dfmts[dfmt], VFFT_methods[method], VFFT_types[type], VFFT_algos[algo], VFFT_op[op]) == 0)
                                                continue;
                                            }

                                        // Get twiddle factors
                                        VFFT_genTwiddle(VFFT_dfmts[dfmt], VFFT_types[type], VFFT_algos[algo], N);

                                        // Get fractional bits
                                        VFFT_getFracBits(VFFT_dfmts[dfmt], N, &qi, &qo);

                                        // Test with sinusoidal/random input
                                        if(ip == 0)
                                            {
                                            // Get input
                                            VFFT_getInput(VFFT_dfmts[dfmt], VFFT_op[op], N, qi, (vcq31 *)fft_in_q31, (vcfloat32 *)fft_in_f32, (vcfloat64 *)fft_in_f64);

                                            // Perform FFT
                                            VFFT_apply(pc, op, dfmt, algo, method, type, lang, brevSz, N);

                                            ires = VFFT_chkOutput(VFFT_dfmts[dfmt], VFFT_op[op], N, qo, (vcq31 *)fft_in_q31, (vcfloat32 *)fft_in_f32, (vcfloat64 *)fft_in_f64);
#ifdef VERBOSE_RESULTS
                                            printf("SINE: Operation = %s, lang = %s, dfmt = %s, algo = %s, method = %s, type = %s, result = %s\n", VFFT_opStr[VFFT_op[op]],
                                                VFFT_ilangStr[VFFT_ilangs[lang]], VFFT_dfmtStr[VFFT_dfmts[dfmt]],
                                                VFFT_algoStr[VFFT_algos[algo]], VFFT_methodStr[VFFT_methods[method]], 
                                                VFFT_typeStr[VFFT_types[type]], ires == 0 ? "Pass" : "Failed");
#endif
                                            res += ires;
                                            }
                                        else
                                            {
                                            // Get input
                                            VFFT_getRandomInput(VFFT_dfmts[dfmt], N, qi, (vcq31 *)fft_in_q31, (vcfloat32 *)fft_in_f32, (vcfloat64 *)fft_in_f64);

                                            // Generate reference output
                                            VFFT_genRefOutput(VFFT_dfmts[dfmt], VFFT_op[op], qi, N);

                                            // Perform FFT
                                            VFFT_apply(pc, op, dfmt, algo, method, type, lang, brevSz, N);

                                            // Compare reference vs dut output
                                            ires = VFFT_chkRandomOutput(VFFT_dfmts[dfmt], VFFT_op[op], N, qo, (vcq31 *)fft_in_q31, (vcfloat32 *)fft_in_f32, (vcfloat64 *)fft_in_f64);

#ifdef VERBOSE_RESULTS
                                            printf("Random: Operation = %s, lang = %s, dfmt = %s, algo = %s, method = %s, type = %s, result = %s\n", VFFT_opStr[VFFT_op[op]],
                                                VFFT_ilangStr[VFFT_ilangs[lang]], VFFT_dfmtStr[VFFT_dfmts[dfmt]],
                                                VFFT_algoStr[VFFT_algos[algo]], VFFT_methodStr[VFFT_methods[method]], 
                                                VFFT_typeStr[VFFT_types[type]], ires == 0 ? "Pass" : "Failed");
#endif

                                            res += ires;
                                            }
                                        }
                                    }
                                }
                            }
                        }

                    }
                }
            }
        }

    printf("res = %d\n", res);

    return res;
}
