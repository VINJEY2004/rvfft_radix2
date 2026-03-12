//
// Copyright VINJEY Software Systems Pvt. Ltd, All Rights Reserved.
//
// All rights reserved. Any attempt or participation in deciphering, decoding,
// reverse engineering or in any way altering the source code is strictly
// prohibited, unless the prior written consent of VINJEY is obtained.
//
// Filename         :  vfft.h
// Description      :  VINJEY Fast Fourier Transform Implementations
// Version Number   :  1.0
//

#ifndef __VFFT_H__
#define __VFFT_H__

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <assert.h>
#include <vcfg.h>

//
// Compile Time Macros
//

// To measure program memory
#ifdef FIXME
#define VINJEY_CODE_SECTION(sym, sect)                __attribute__((section(sect)))
#else
#define VINJEY_CODE_SECTION(sym, sect)                
#endif

// Size of Bitreversal table
#if VFFT_MAX_FFT_SIZE == 16
#define VFFT_MAX_BREV_SIZE                            24
#elif VFFT_MAX_FFT_SIZE == 32
#define VFFT_MAX_BREV_SIZE                            48
#elif VFFT_MAX_FFT_SIZE == 64
#define VFFT_MAX_BREV_SIZE                            112
#elif VFFT_MAX_FFT_SIZE == 128
#define VFFT_MAX_BREV_SIZE                            224
#elif VFFT_MAX_FFT_SIZE == 256
#define VFFT_MAX_BREV_SIZE                            480
#elif VFFT_MAX_FFT_SIZE == 512
#define VFFT_MAX_BREV_SIZE                            960
#elif VFFT_MAX_FFT_SIZE == 1024
#define VFFT_MAX_BREV_SIZE                            1984
#elif VFFT_MAX_FFT_SIZE == 2048
#define VFFT_MAX_BREV_SIZE                            3968
#elif VFFT_MAX_FFT_SIZE == 4096
#define VFFT_MAX_BREV_SIZE                            8064
#elif VFFT_MAX_FFT_SIZE == 8192
#define VFFT_MAX_BREV_SIZE                            16128
#else
#error "Invalid VFFT_MAX_DFT_SIZE. Valid values are powers of 2 b/w 16 to 8192"
#endif

// lengthof array
#define lengthof(a)                                   sizeof(a)/sizeof(a[0])

// Definition of M_PI
#ifndef M_PI
#define M_PI                                          3.14159265358979323846
#endif

// 1/sqrt(2)
#define VFFT_ISQRT_2                                  (0.70710678118654752440084436210485)

// sqrt(3/2)
#define VFFT_SQRT3_2                                  (0.86602540378443864676372317075294)

// cos(pi/8)
#define VFFT_CPI_8                                    (0.92387953251128673848313610506011)

// sin(pi/8)
#define VFFT_SPI_8                                    (0.38268343236508978177923268049199)

// cos(pi/8) + sin(pi/8)
#define VFFT_COS_PLS_SIN_8                            (1.30656296487637657577352001680993)

// cos(pi/8) - sin(pi/8)
#define VFFT_COS_MIN_SIN_8                            (0.54119610014619690119275219331030)

// To convert to fixed point
#define VFFT_TO_FIX(x, q)                             ((x) >= 0 ? ((((double)(x) * ((long long)1 << q) + 0.5) >= 0x7FFFFFFF) ? 0x7FFFFFFF : \
                                                      ((int)((double)(x) * ((long long)1 << q) + 0.5))) : \
                                                      ((((double)(x) * ((long long)1 << q) - 0.5) <= (int)0x80000000) ? (int)0x80000000 : \
                                                      ((int)((double)(x) * ((long long)1 << q) - 0.5))))

// 1/sqrt(2) in q31 format
#define VFFT_ISQRT_2_FX                               VFFT_TO_FIX(VFFT_ISQRT_2, 31)

// cos(pi/8)
#define VFFT_CPI_8_FX                                 VFFT_TO_FIX(VFFT_CPI_8, 31)

// sin(pi/8)
#define VFFT_SPI_8_FX                                 VFFT_TO_FIX(VFFT_SPI_8, 31)

// cos(pi/8) in q30 format
#define VFFT_CPI_8_in3_FX                             VFFT_TO_FIX(VFFT_CPI_8, 30)

// sin(pi/8) in q30 format
#define VFFT_SPI_8_in3_FX                             VFFT_TO_FIX(VFFT_SPI_8, 30)

// 1/sqrt(2) in q30 format
#define VFFT_ISQRT_2_in3_FX                           VFFT_TO_FIX(VFFT_ISQRT_2, 30)

// cos(pi/8) + sin(pi/8) in q30 format
#define VFFT_COS_PLS_SIN_8_FX                         VFFT_TO_FIX(VFFT_COS_PLS_SIN_8, 30)

// cos(pi/8) - sin(pi/8) in q30 format
#define VFFT_COS_MIN_SIN_8_FX                         VFFT_TO_FIX(VFFT_COS_MIN_SIN_8, 30)

// Maximum Factor for Generic FFT
#define VFFT_MAX_FACTOR                               7

//
// Enumerations
//

// Performance counters
typedef enum __vfft_pc
{
    VFFT_PC_CYCLE = 0,                                // Cycles count
    VFFT_PC_INST = 1,                                 // Instructions count
    VFFT_PC_LD_HAZARD = 2,                            // Load Hazard
    VFFT_PC_JMP_HAZARD = 3,                           // Jump Hazard
    VFFT_PC_LOAD = 4,                                 // Load count
    VFFT_PC_STORE = 5,                                // Store count
    VFFT_PC_JMP = 6,                                  // Jump count
    VFFT_PC_CBR = 7,                                  // Conditional branches count
    VFFT_PC_CBRT = 8,                                 // Conditional branches taken count
    VFFT_PC_CINST = 9                                 // Compressed instructions count
} VFFT_PerfCounter;

// FFT Operation
typedef enum __vfft_op
{
    VFFT_OP_CFFT = 0,                                 // Complex FFT
} VFFT_Operation;

// Implementation languages
typedef enum __vfft_ilang
{
    VFFT_ILANG_C = 0,                                 // C Implementation
    VFFT_ILANG_ASM = 1                                // Assembly Implementation
} VFFT_ILang;

// Data formats
typedef enum __vfft_dfmt
{
    VFFT_DFMT_F64 = 0,                                // Double precision floating point 
    VFFT_DFMT_F32 = 1,                                // Single precision floating point FFT
    VFFT_DFMT_Q31 = 2,                                // Unscaled FFT
    VFFT_DFMT_Q31S                                    // Scaled FFT
} VFFT_DFmt;

// Methods
typedef enum __vfft_method
{
    VFFT_METHOD_DIT = 0,                              // Decimation in time
} VFFT_Method;

// FFT Type
typedef enum __vfft_type
{
    VFFT_TYPE_IP_BFY = 0,                             // Inplace implementation with butterfly inner loop
    VFFT_TYPE_IP_SET = 1,                             // Inplace implementation with set inner loop
    VFFT_TYPE_IP_TW3 = 2,                             // Inplace implementation with 3 multiplication twiddle
    VFFT_TYPE_OP_OUT = 3                              // Out-of-place implementation 
} VFFT_Type;

// FFT Algorithm
typedef enum __vfft_algo
{
    VFFT_ALGO_R2 = 0,                                 // Radix-2 implementation
} VFFT_Algo;

//
// Typedefs 
//

// Data types
typedef int vq31;
typedef int vint;
typedef int vint32;
typedef short vq15;
typedef short vint16;
typedef long long vint64;
typedef unsigned short vuint16;
typedef unsigned int vuint32;
typedef unsigned long long vuint64;
typedef float vfloat32;
typedef double vfloat64;

//
// Structures
//

// Complex q31 data type
typedef struct __vcq31
{
    vq31              re;
    vq31              im;
} vcq31;

// Complex vfloat32 data type
typedef struct __vcf32
{
    vfloat32          re;
    vfloat32          im;
} vcfloat32;

// Complex vfloat64 data type
typedef struct __vcf64
{
    vfloat64          re;
    vfloat64          im;
} vcfloat64;

// Function map
typedef struct __vfft_fmap
{
    VFFT_Operation      oper;              // Operation
    VFFT_DFmt           dfmt;              // Data format
    VFFT_Algo           algo;              // Algorithm
    VFFT_Method         method;            // Method
    VFFT_Type           type;              // Type
    VFFT_ILang          ilang;             // Language
    void                *fxn;
} VFFT_FxnMap;

// Generic Radix FFT Information
typedef struct __fft_grad_info
{
    double         *twiddle;
    int            facCnt;
    int            factors[16];
} FFT_GRAD_Info;

//
// FFT Function Prototypes
//

typedef void (*VFFT_ipFxn_f64)(vfloat64 *in, vfloat64 *twiddle, vuint16 *brev, vint brevSz, vint N);
typedef void (*VFFT_ipFxn_f32)(vfloat32 *in, vfloat32 *twiddle, vuint16 *brev, vint brevSz, vint N);
typedef void (*VFFT_ipFxn_i32)(vq31 *in, vq31 *twiddle, vuint16 *brev, vint brevSz, vint N);

typedef void (*VFFT_opFxn_f64)(vfloat64 *in, vfloat64 *out, vfloat64 *twiddle, vint N);
typedef void (*VFFT_opFxn_f32)(vfloat32 *in, vfloat32 *out, vfloat32 *twiddle, vint N);
typedef void (*VFFT_opFxn_i32)(vq31 *in, vq31 *out, vq31 *twiddle, vint N);

// Performance counters in EspressIf MCUs
#ifdef ESPRESSIF_MCU
void VT2F_E_RV_PCNT_start(VFFT_PerfCounter pc);
vuint32 VT2F_E_RV_PCNT_stop();
#endif

//
// Straight forward DFT Implementation
//

// Implementation of straight forward complex-dft
void cdft(vfloat64 *in, vfloat64 *out, int N);

// Twiddle factor generation functions
void VFFT_genTwiddle2_f64(vfloat64 *twiddle, int N);
void VFFT_genTwiddle2_f32(vfloat32 *twiddle, int N);
void VFFT_genTwiddle2_q31(vq31 *twiddle, int N);
void VFFT_genTwiddle2_3_f64(vfloat64 *twiddle, int N);
void VFFT_genTwiddle2_3_f32(vfloat32 *twiddle, int N);
void VFFT_genTwiddle2_3_q31(vq31 *twiddle, int N);


// Sorting Routines
vint VFFT_genBitRevTab(vuint16 *in, int n);
void VFFT_bsort_q31(vq31 *in, vuint16 *brevTab, int brevSz);
void VFFT_bsort_q31s(vq31 *in, vuint16 *brevTab, int brevSz);
void VFFT_bsort_f64(vfloat64 *in, vuint16 *brevTab, int brevSz);
void VFFT_bsort_f32(vfloat32 *in, vuint16 *brevTab, int brevSz);

// Misc routines
int VFFT_ilog2(int N);

// Dummy
void VFFT_dummy_in_f64(vfloat64 *in, vfloat64 *twiddle, vuint16 *brevTab, int brevSz, int N);
void VFFT_dummy_in_f32(vfloat32 *in, vfloat32 *twiddle, vuint16 *brevTab, int brevSz, int N);
void VFFT_dummy_in_i32(vq31 *in, vq31 *twiddle, vuint16 *brevTab, int brevSz, int N);
void VFFT_dummy_out_f64(vfloat64 *input, vfloat64 *output, vfloat64 *twiddle, int N);
void VFFT_dummy_out_f32(vfloat32 *input, vfloat32 *output, vfloat32 *twiddle, int N);
void VFFT_dummy_out_i32(vq31 *input, vq31 *output, vq31 *twiddle, int N);

// EspressIf MCUs Performance counter functions
void VT2F_EC_PC_start(VFFT_PerfCounter pc);
vuint32 VT2F_EC_PC_stop();

// Radix-2 FFT Implementation
void VCFFT_dit2_in_f64(vfloat64 *in, vfloat64 *twiddle, vuint16 *brevTab, int brevSz, int N);
void VCFFT_dit2_in_f64_asm(vfloat64 *in, vfloat64 *twiddle, vuint16 *brevTab, int brevSz, int N);
void VCFFT_dit2_ins_f64(vfloat64 *in, vfloat64 *twiddle, vuint16 *brevTab, int brevSz, int N);
void VCFFT_dit2_in3_f64(vfloat64 *in, vfloat64 *twiddle, vuint16 *brevTab, int brevSz, int N);
void VCFFT_dit2_out_f64(vfloat64 *input, vfloat64 *output, vfloat64 *twiddle, int N);

void VCFFT_dit2_in_f32(vfloat32 *in, vfloat32 *twiddle, vuint16 *brevTab, int brevSz, int N);
void VCFFT_dit2_in_f32_asm(vfloat32 *in, vfloat32 *twiddle, vuint16 *brevTab, int brevSz, int N);
void VCFFT_dit2_ins_f32(vfloat32 *in, vfloat32 *twiddle, vuint16 *brevTab, int brevSz, int N);
void VCFFT_dit2_in3_f32(vfloat32 *in, vfloat32 *twiddle, vuint16 *brevTab, int brevSz, int N);
void VCFFT_dit2_out_f32(vfloat32 *input, vfloat32 *output, vfloat32 *twiddle, int N);

void VCFFT_dit2_in_q31(vq31 *in, vq31 *twiddle, vuint16 *brevTab, int brevSz, int N);
void VCFFT_dit2_in_q31_asm(vq31 *in, vq31 *twiddle, vuint16 *brevTab, int brevSz, int N);
void VCFFT_dit2_ins_q31(vq31 *in, vq31 *twiddle, vuint16 *brevTab, int brevSz, int N);
void VCFFT_dit2_in3_q31(vq31 *in, vq31 *twiddle, vuint16 *brevTab, int brevSz, int N);
void VCFFT_dit2_out_q31(vq31 *input, vq31 *output, vq31 *twiddle, int N);

void VCFFT_dit2_in_q31s(vq31 *in, vq31 *twiddle, vuint16 *brevTab, int brevSz, int N);
void VCFFT_dit2_in_q31s_asm(vq31 *in, vq31 *twiddle, vuint16 *brevTab, int brevSz, int N);
void VCFFT_dit2_ins_q31s(vq31 *in, vq31 *twiddle, vuint16 *brevTab, int brevSz, int N);
void VCFFT_dit2_in3_q31s(vq31 *in, vq31 *twiddle, vuint16 *brevTab, int brevSz, int N);
void VCFFT_dit2_out_q31s(vq31 *input, vq31 *output, vq31 *twiddle, int N);

#endif

