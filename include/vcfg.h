//
// Copyright VINJEY Software Systems Pvt. Ltd, All Rights Reserved.
//
// All rights reserved. Any attempt or participation in deciphering, decoding,
// reverse engineering or in any way altering the source code is strictly
// prohibited, unless the prior written consent of VINJEY is obtained.
//
// Filename         :  vcfg.h
// Description      :  Configuration parameters
// Version Number   :  1.0
//

#ifndef __VCFG_H__
#define __VCFG_H__

//
// VFFT_OPT_LEVEL
//     0:    No optimization
//     1:    Specialized Stage 0
//     2:    Specialized Stage 0 and 1
//     3:    Specialized Stage 0, 1 and 2
//
// In case of Mixed Radix, mandatory specialized stage is not considered as 
// a stage for specialized implementation as that is always required.
//

// Optimization Level
#define VFFT_OPT_LEVEL                                3

//
// VFFT_ACCURACY_LEVEL
//     0:    Lowest accuracy
//     1:    Medium accuracy
//     2:    High accuracy
//

// Accuracy level
#define VFFT_ACCURACY_LEVEL                           0


// Combine stages in Radix-2 to reduce load/store
// #define VFFT_COMBINE_STAGES

// Unroll count for bit reversal sorting
#define VFFT_BREV_UROLL_CNT                           1

// Unroll count for stage 0
#define VFFT_STG0_UROLL_CNT                           1

// Unroll count for stage 1
#define VFFT_STG1_UROLL_CNT                           1

// Unroll count for stage 2
#define VFFT_STG2_UROLL_CNT                           1

// Unroll count for stage x
#define VFFT_STGX_UROLL_CNT                           1

// Minimum FFT Size for processing
#define VFFT_MIN_FFT_SIZE                             16

// Maximum DFT Size for processing
#define VFFT_MAX_FFT_SIZE                             8192


//
// Platforms
//

// #define ESPRESSIF_MCU

// Platform is PC
#define PLATFORM_PC                                   0

// Platform is RISC-V
#define PLATFORM_RV                                   1

#ifdef ESPRESSIF_MCU
#define PLATFORM                                      PLATFORM_RV
#endif

// Default platform
#ifndef PLATFORM
#define PLATFORM                                      PLATFORM_PC
#endif

//
// RISC-V Variants
//

// RISC-V ISA Version is RV64G
#define RV_ISA_64G                                    0

// RISC-V ISA Version is RV64I
#define RV_ISA_64I                                    1

// RISC-V ISA Version is RV32G
#define RV_ISA_32G                                    2

// RISC-V ISA Version is RV32I
#define RV_ISA_32I                                    3

#ifdef ESPRESSIF_MCU
#define RV_ISA                                        RV_ISA_32I
#endif

// Default RISC-V ISA
#ifndef RV_ISA
#define RV_ISA                                        RV_ISA_64G
#endif

#define INLINE                                        inline

#endif
