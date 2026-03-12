#
# Copyright VINJEY Software Systems Pvt. Ltd, All Rights Reserved.
#
# All rights reserved. Any attempt or participation in deciphering, decoding,
# reverse engineering or in any way altering the source code is strictly
# prohibited, unless the prior written consent of VINJEY is obtained.
#
# Filename         :  vt2f_fft_rv_q31_asm.S
# Description      :  FFT Implementation for RISC-V CPU
# Version Number   :  1.0
#

#include "vcfg.h"

// Type of multiplication used
#define VFFT_RV_FX_MUL_TYPE_ROUNDING                  0

// Type of multiplication used
#define VFFT_RV_FX_MUL_TYPE_TRUNC                     1

// Type of multiplication used
#define VFFT_RV_FX_MUL_TYPE_SK_LSB                    2

// Type of multiplication used
#define VFFT_RV_FX_MUL_TYPE                           VFFT_RV_FX_MUL_TYPE_TRUNC

// 1/sqrt(2)
#define VFFT_RV_ISQRT2_FX                             1518500250

#
# Code for Q31 multiplications used for RV32 and RV64
#

#if __riscv_xlen == 32

#
# q31m
#     DST, OP1, OP2: Destination and source registers. Source and
#     destination operand cannot be same. For Rounding option, 
#     t5: 0x40000000 and a6 and a7: scratch
#

.macro q31m DST, OP1, OP2
#if VFFT_RV_FX_MUL_TYPE == VFFT_RV_FX_MUL_TYPE_SK_LSB
    mulh            \DST, \OP1, \OP2
    slli            \DST, \DST, 1
#endif    
#if VFFT_RV_FX_MUL_TYPE == VFFT_RV_FX_MUL_TYPE_TRUNC
    mulh            \DST, \OP1, \OP2
    mul             a6, \OP1, \OP2
    slli            \DST, \DST, 1
    srli            a6, a6, 31
    or              \DST, \DST, a6
#endif    
#if VFFT_RV_FX_MUL_TYPE == VFFT_RV_FX_MUL_TYPE_ROUNDING
    mulh            \DST, \OP1, \OP2
    mul             a7, \OP1, \OP2
    add             a7, a7, t5
    sltu            a6, a7, t5
    add             \DST, \DST, a6
    slli            \DST, \DST, 1
    srli            a7, a7, 31
    or              \DST, \DST, a7
#endif    
.endm

.macro q31m_in3 DST, OP1, OP2
#if VFFT_RV_FX_MUL_TYPE == VFFT_RV_FX_MUL_TYPE_SK_LSB
    mulh            \DST, \OP1, \OP2
    slli            \DST, \DST, 1
#endif
#if VFFT_RV_FX_MUL_TYPE == VFFT_RV_FX_MUL_TYPE_TRUNC
    mulh            \DST, \OP1, \OP2
    mul             \OP1, \OP1, \OP2
    slli            \DST, \DST, 1
    srli            \OP1, \OP1, 31
    or              \DST, \DST, \OP1
#endif 
#if VFFT_RV_FX_MUL_TYPE == VFFT_RV_FX_MUL_TYPE_ROUNDING
    mulh            \DST, \OP1, \OP2
    mul             \OP1, \OP1, \OP2
    add             \OP1, \OP1, x4
    sltu            a2, \OP1, x4
    add             \DST, \DST, a2
    slli            \DST, \DST, 1
    srli            \OP1, \OP1, 31
    or              \DST, \DST, \OP1
#endif    
.endm

.macro q30m DST, OP1, OP2
#if VFFT_RV_FX_MUL_TYPE == VFFT_RV_FX_MUL_TYPE_SK_LSB
    mulh            \DST, \OP1, \OP2
    slli            \DST, \DST, 2
#endif 
#if VFFT_RV_FX_MUL_TYPE == VFFT_RV_FX_MUL_TYPE_TRUNC
    mulh            \DST, \OP1, \OP2
    mul             \OP1, \OP1, \OP2
    slli            \DST, \DST, 2
    srli            \OP1, \OP1, 30
    or              \DST, \DST, \OP1
#endif   
#if VFFT_RV_FX_MUL_TYPE == VFFT_RV_FX_MUL_TYPE_ROUNDING
    mulh            \DST, \OP1, \OP2
    mul             \OP1, \OP1, \OP2
    add             \OP1, \OP1, x4
    sltu            a2, \OP1, x4
    add             \DST, \DST, a2
    slli            \DST, \DST, 2
    srli            \OP1, \OP1, 30
    or              \DST, \DST, \OP1
#endif        
.endm

#
# q31s
#     DST, OP1, OP2: Destination and source registers. Source and
#     destination operand cannot be same. For Rounding option, 
#     t5 is used as scratch
#

.macro q31s DST, OP1, OP2
#if VFFT_RV_FX_MUL_TYPE == VFFT_RV_FX_MUL_TYPE_SK_LSB    
    mulh            \DST, \OP1, \OP2
#endif    
#if VFFT_RV_FX_MUL_TYPE == VFFT_RV_FX_MUL_TYPE_TRUNC
    mulh            \DST, \OP1, \OP2
#endif    
#if VFFT_RV_FX_MUL_TYPE == VFFT_RV_FX_MUL_TYPE_ROUNDING
    mulh            \DST, \OP1, \OP2
    mul             \OP1, \OP1, \OP2
    srli            \OP1, \OP1, 31
    add             \DST, \DST, \OP1
#endif    
.endm

#elif __riscv_xlen == 64

#
# q31m
#     DST, OP1, OP2: Destination and source registers. Source and
#     destination operand cannot be same. For Rounding option, 
#     t5: 0x40000000
#

.macro q31m DST, OP1, OP2
#if VFFT_RV_FX_MUL_TYPE == VFFT_RV_FX_MUL_TYPE_SK_LSB || VFFT_RV_FX_MUL_TYPE == VFFT_RV_FX_MUL_TYPE_TRUNC
    mul             \DST, \OP1, \OP2
    srai            \DST, \DST, 31
#endif    
#if VFFT_RV_FX_MUL_TYPE == VFFT_RV_FX_MUL_TYPE_ROUNDING
    mul             \DST, \OP1, \OP2
    add             \DST, \DST, t5
    srai            \DST, \DST, 31
#endif    
.endm

#
# q31s
#     DST, OP1, OP2: Destination and source registers. Source and
#     destination operand cannot be same. For Rounding option, 
#     t5: 0x80000000
#

.macro q31s DST, OP1, OP2
#if VFFT_RV_FX_MUL_TYPE == VFFT_RV_FX_MUL_TYPE_SK_LSB || VFFT_RV_FX_MUL_TYPE == VFFT_RV_FX_MUL_TYPE_TRUNC
    mul             \DST, \OP1, \OP2
    srai            \DST, \DST, 32
#endif    
#if VFFT_RV_FX_MUL_TYPE == VFFT_RV_FX_MUL_TYPE_ROUNDING
    mul             \DST, \OP1, \OP2
    add             \DST, \DST, t5
    srai            \DST, \DST, 32
#endif    

#else
#error "Incorrect RISC-V XLEN"
#endif

#
# top = in;
# bottom = in + 2;
#
# for(setIdx = 0; setIdx < setsCnt; setIdx++)
#     {
#     tre = top[0];                                  tim = top[1];
#     bre = bottom[0];                               bim = bottom[1];
#     top[0] = tre + bre;                            top[1] = tim + bim;
#     bottom[0] = tre - bre;                         bottom[1] = tim - bim;
#     top += 4;                                      bottom += 4;
#     }
#
# t0: top
# ft0: tre            ft1: tim
# ft2: bre            ft3: bim
# ft4: scratch        ft5: scratch
# 

.macro MACRO_CFFT_DIT2_IN_STAGE0_Q31
    lw              s0, 0(t0)
    lw              s1, 4(t0)
    lw              s2, 8(t0)
    lw              s3, 12(t0)

    add             s4, s0, s2
    add             s5, s1, s3
    sw              s4, 0(t0)
    sw              s5, 4(t0)

    sub             s4, s0, s2
    sub             s5, s1, s3
    sw              s4, 8(t0)
    sw              s5, 12(t0)

    addi            t0, t0, 16
.endm

.macro MACRO_CFFT_DIT2_IN_STAGE0_Q31S
    lw              s0, 0(t0)
    lw              s2, 8(t0)
    lw              s1, 4(t0)
    lw              s3, 12(t0)

    add             s4, s0, s2
    add             s5, s1, s3
    srai            s4, s4, 1
    srai            s5, s5, 1
    sw              s4, 0(t0)
    sw              s5, 4(t0)

    sub             s4, s0, s2
    sub             s5, s1, s3
    srai            s4, s4, 1
    srai            s5, s5, 1
    sw              s4, 8(t0)
    sw              s5, 12(t0)

    addi            t0, t0, 16
.endm

#
# Trivial Twiddles Stage 1
# top = in;
# bottom = in + bfyCnt * 2;
#
# for(setIdx = 0; setIdx < setsCnt; setIdx++)
#     {
#     bre = bottom[0];                              bim = bottom[1];
#     tre = top[0];                                 tim = top[1];
#     top[0] = tre + bre;                           top[1] = tim + bim;
#     bottom[0] = tre - bre;                        bottom[1] = tim - bim;
#
#     bre = bottom[2];                              bim = bottom[3];
#     tre = top[2];                                 tim = top[3];
#     top[2] = tre + bim;                           top[3] = tim - bre;
#     bottom[2] = tre - bim;                        bottom[3] = tim + bre;
#
#     top += 8;                                     bottom += 8;
#     }
#
# t0: top
# ft0: tre            ft1: tim
# ft2: bre            ft3: bim
# ft4: scratch        ft5: scratch
#

.macro MACRO_CFFT_DIT2_IN_STAGE1_Q31
    # Bfy 0
    lw              s0, (t0)
    lw              s1, 4(t0)
    lw              s2, 16(t0)
    lw              s3, 20(t0)

    add             s4, s0, s2
    add             s5, s1, s3
    sw              s4, (t0)
    sw              s5, 4(t0)

    sub             s4, s0, s2 
    sub             s5, s1, s3 
    sw              s4, 16(t0)
    sw              s5, 20(t0)

    # Bfy 1
    lw              s1, 12(t0)
    lw              s2, 24(t0)
    lw              s0, 8(t0)
    lw              s3, 28(t0)

    sub             s5, s1, s2
    add             s4, s0, s3
    sw              s4, 8(t0)
    sw              s5, 12(t0)

    sub             s4, s0, s3
    add             s5, s1, s2
    sw              s4, 24(t0)
    sw              s5, 28(t0)

    addi            t0, t0, 32
.endm

.macro MACRO_CFFT_DIT2_IN_STAGE1_Q31S
    # Bfy 0
    lw              s0, (t0)
    lw              s2, 16(t0)
    lw              s1, 4(t0)
    lw              s3, 20(t0)

    add             s4, s0, s2
    add             s5, s1, s3
    srai            s4, s4, 1
    srai            s5, s5, 1
    sw              s4, (t0)
    sw              s5, 4(t0)

    sub             s4, s0, s2
    sub             s5, s1, s3
    srai            s4, s4, 1
    srai            s5, s5, 1
    sw              s4, 16(t0)
    sw              s5, 20(t0)

    # Bfy 1
    lw              s0, 8(t0)
    lw              s3, 28(t0)
    lw              s1, 12(t0)
    lw              s2, 24(t0)

    add             s4, s0, s3
    sub             s5, s1, s2
    srai            s4, s4, 1
    srai            s5, s5, 1
    sw              s4, 8(t0)
    sw              s5, 12(t0)

    sub             s4, s0, s3
    add             s5, s1, s2
    srai            s4, s4, 1
    srai            s5, s5, 1
    sw              s4, 24(t0)
    sw              s5, 28(t0)

    addi            t0, t0, 32
.endm

#
# Trivial/Semi Trivial Twiddles Stage 2
# top = in;
#
# for(setIdx = 0; setIdx < setsCnt; setIdx++)
#     {
#     bre = top[8];                                         bim = top[9];
#     tre = top[0];                                         tim = top[1];
#     top[0] = tre + bre;                                   top[1] = tim + bim;
#     top[8] = tre - bre;                                   top[9] = tim - bim;
# 
#     bre = top[10];                                        bim = top[11];
#     tre = top[2];                                         tim = top[3];
#     top[2] = tre + VFFT_RV_ISQRT_2 * (bre + bim);         top[3] = tim + VFFT_RV_ISQRT_2 * (bim - bre);
#     top[10] = tre - VFFT_RV_ISQRT_2 * (bre + bim);        top[11] = tim - VFFT_RV_ISQRT_2 * (bim - bre);
# 
#     bre = top[12];                                        bim = top[13];
#     tre = top[4];                                         tim = top[5];
#     top[4] = tre + bim;                                   top[5] = tim - bre;
#     top[12] = tre - bim;                                  top[13] = tim + bre;
# 
#     bre = top[14];                                        bim = top[15];
#     tre = top[6];                                         tim = top[7];
#     top[6] = tre + VFFT_RV_ISQRT_2 * (bim - bre);         top[7] = tim + VFFT_RV_ISQRT_2 * (-bim - bre);
#     top[14] = tre - VFFT_RV_ISQRT_2 * (bim - bre);        top[15] = tim - VFFT_RV_ISQRT_2 * (-bim - bre);*/
#     }
#
# t0: top
# ft0: tre            ft1: tim
# ft2: bre            ft3: bim
# ft4: scratch        ft5: scratch
# ft6: ISQRT2
#

.macro MACRO_CFFT_DIT2_IN_STAGE2_Q31
    # Bfy 0
    lw              s0, (t0) 
    lw              s2, 32(t0)
    lw              s1, 4(t0)
    lw              s3, 36(t0)

    add             s4, s0, s2
    add             s5, s1, s3
    sw              s4, (t0)
    sw              s5, 4(t0)

    sub             s4, s0, s2
    sub             s5, s1, s3
    sw              s4, 32(t0)
    sw              s5, 36(t0)

    # Bfy 1
    lw              s2, 40(t0)
    lw              s3, 44(t0)
    lw              s0, 8(t0)
    lw              s1, 12(t0)

    add             s4, s2, s3
    sub             s5, s3, s2
    q31m            s2, s4, t6
    q31m            s3, s5, t6
    
    add             s4, s0, s2
    add             s5, s1, s3
    sw              s4, 8(t0)
    sw              s5, 12(t0)

    sub             s4, s0, s2
    sub             s5, s1, s3
    sw              s4, 40(t0)
    sw              s5, 44(t0)

    # Bfy 2
    lw              s1, 20(t0)
    lw              s2, 48(t0)
    lw              s0, 16(t0)
    lw              s3, 52(t0)

    sub             s5, s1, s2
    add             s4, s0, s3
    sw              s4, 16(t0)
    sw              s5, 20(t0)

    sub             s4, s0, s3
    add             s5, s1, s2
    sw              s4, 48(t0)
    sw              s5, 52(t0)

    # Bfy 3
    lw              s2, 56(t0)
    lw              s3, 60(t0)
    lw              s0, 24(t0)
    lw              s1, 28(t0)

    sub             s4, s3, s2
    add             s5, s3, s2
    q31m            s2, s4, t6
    q31m            s3, s5, t6

    add             s4, s0, s2
    sub             s5, s1, s3
    sw              s4, 24(t0)
    sw              s5, 28(t0)

    sub             s4, s0, s2
    add             s5, s1, s3
    sw              s4, 56(t0)
    sw              s5, 60(t0)

    addi            t0, t0, 64
.endm

.macro MACRO_CFFT_DIT2_IN_STAGE2_Q31S
    # Bfy 0
    lw              s0, (t0)
    lw              s2, 32(t0)
    lw              s1, 4(t0)
    lw              s3, 36(t0)

    add             s4, s0, s2
    add             s5, s1, s3
    srai            s4, s4, 1
    srai            s5, s5, 1
    sw              s4, (t0)
    sw              s5, 4(t0)

    sub             s4, s0, s2
    sub             s5, s1, s3
    srai            s4, s4, 1
    srai            s5, s5, 1
    sw              s4, 32(t0)
    sw              s5, 36(t0)

    # Bfy 1
    lw              s0, 8(t0)
    lw              s1, 12(t0)
    lw              s2, 40(t0)
    lw              s3, 44(t0)
    srai            s0, s0, 1
    srai            s1, s1, 1

    add             s4, s2, s3
    sub             s5, s3, s2
    q31s            s2, s4, t6
    q31s            s3, s5, t6
    
    add             s4, s0, s2
    add             s5, s1, s3
    sw              s4, 8(t0)
    sw              s5, 12(t0)

    sub             s4, s0, s2
    sub             s5, s1, s3
    sw              s4, 40(t0)
    sw              s5, 44(t0)

    # Bfy 2
    lw              s0, 16(t0)
    lw              s3, 52(t0)
    lw              s1, 20(t0)
    lw              s2, 48(t0)

    add             s4, s0, s3
    sub             s5, s1, s2
    srai            s4, s4, 1
    srai            s5, s5, 1
    sw              s4, 16(t0)
    sw              s5, 20(t0)

    sub             s4, s0, s3
    add             s5, s1, s2
    srai            s4, s4, 1
    srai            s5, s5, 1
    sw              s4, 48(t0)
    sw              s5, 52(t0)

    # Bfy 3
    lw              s0, 24(t0)
    lw              s1, 28(t0)
    lw              s2, 56(t0)
    lw              s3, 60(t0)
    srai            s0, s0, 1
    srai            s1, s1, 1

    sub             s4, s3, s2
    add             s5, s3, s2
    q31s            s2, s4, t6
    q31s            s3, s5, t6

    add             s4, s0, s2
    sub             s5, s1, s3
    sw              s4, 24(t0)
    sw              s5, 28(t0)

    sub             s4, s0, s2
    add             s5, s1, s3
    sw              s4, 56(t0)
    sw              s5, 60(t0)

    addi            t0, t0, 64
.endm

#
#   for(bfyIdx = 0; bfyIdx < bfyCnt; bfyIdx++)
#       {
#       tre = top[bfyIdx * 2];                tim = top[bfyIdx * 2 + 1];
#       bre = bottom[bfyIdx * 2];             bim = bottom[bfyIdx * 2 + 1];
#       tre = tw[0];                          tim = tw[1];
#       tmp = bre * tre - bim * tim;          bim = bre * tim + bim * tre;
#       bre = tmp;
#
#       top[bfyIdx * 2] = tre + bre;          top[bfyIdx * 2 + 1] = tim + bim;
#       bottom[bfyIdx * 2] = tre - bre;       bottom[bfyIdx * 2 + 1] = tim - bim;
#
#       tw += twIncr;
#       }
#
# t1: tw               t3: twIncr
# t4: bottom-top       a5: end of top
# t0: top              a4: bottom    
# ft0: tre             ft1: tim
# ft2: bre             ft3: bim
# ft4: twRe            ft5: twIm
#

.macro MACRO_CFFT_DIT2_ILOOP_Q31
    # Loading inputs for butterfly
    add             a4, t0, t4
    lw              s2, (a4)
    lw              s4, (t1)
    lw              s3, 4(a4)
    lw              s5, 4(t1)

    # tmp = bre * tre - bim * tim;          
    # bim = bre * tim + bim * tre;
    q31m            s0, s2, s4
    q31m            s1, s3, s5
    sub             s0, s0, s1

    q31m            s1, s2, s5
    q31m            s2, s3, s4
    add             s1, s1, s2

    lw              s2, (t0)
    lw              s3, 4(t0)

    # Compute and store top and bottom
    add             s4, s0, s2
    add             s5, s1, s3
    sw              s4, (t0)
    sw              s5, 4(t0)

    sub             s4, s2, s0
    sub             s5, s3, s1
    sw              s4, (a4)
    sw              s5, 4(a4)

    # Update pointers
    add             t1, t1, t3
    addi            t0, t0, 8
.endm

.macro MACRO_CFFT_DIT2_ILOOP_Q31S
    # Loading inputs for butterfly
    add             a4, t0, t4
    lw              s2, (a4)
    lw              s4, (t1)
    lw              s3, 4(a4)
    lw              s5, 4(t1)

    # tmp = bre * tre - bim * tim;          
    # bim = bre * tim + bim * tre;
    q31s            s0, s2, s4
    q31s            s1, s3, s5
    sub             s0, s0, s1

    q31s            s1, s2, s5
    q31s            s2, s3, s4
    add             s1, s1, s2

    lw              s2, (t0)
    lw              s3, 4(t0)
    srai            s2, s2, 1
    srai            s3, s3, 1

    # Compute and store top and bottom
    add             s4, s0, s2
    add             s5, s1, s3
    sw              s4, (t0)
    sw              s5, 4(t0)

    sub             s4, s2, s0
    sub             s5, s3, s1
    sw              s4, (a4)
    sw              s5, 4(a4)

    # Update pointers
    add             t1, t1, t3
    addi            t0, t0, 8
.endm

#
# VCFFT_dit2_in_q31_int(input, twiddle, stages)
#
# a0:    input                       t0:   top
# a1:    twiddle                     t1:   tw
# a2:    stages                      t2:   1
# a3:    input + 2N                  t3:   twIncr
# a4:    bottom                      t4:   bottom - top
# a5:    End of set                  t5:   0x40000000
# a6:    Scratch for q31m            t6:   1/sqrt(2)
# a7:    Scratch for q31m
#

    .section ".fftCode", "ax"

.global VCFFT_dit2_in_q31_int
VCFFT_dit2_in_q31_int:
    # Save registers
    addi            sp, sp, -32
    sw              s0, 0(sp)
    sw              s1, 4(sp)
    sw              s2, 8(sp)
    sw              s3, 12(sp)
    sw              s4, 16(sp)
    sw              s5, 20(sp)
    li              t5, 0x40000000

    # Initialize t2, twIncr, a3
    addi            t2, x0, 1
    sll             a3, t2, a2
    slli            t3, a3, 2
    slli            a3, a3, 3
    add             a3, a0, a3

#if VFFT_OPT_LEVEL == 0
    mv              t1, a1
    addi            t4, x0, 8
    slli            t3, t3, 1
#endif

#if VFFT_OPT_LEVEL > 0
    # Stage 0
    mv              t0, a0
1:
    .rept VFFT_STG0_UROLL_CNT
    MACRO_CFFT_DIT2_IN_STAGE0_Q31
    .endr
    bne             t0, a3, 1b
#endif

#if VFFT_OPT_LEVEL == 1
    mv              t1, a1
    addi            t4, x0, 16
    add             a2, a2, -1
#endif

#if VFFT_OPT_LEVEL > 1
    # Stage 1
    mv              t0, a0

1:    
    .rept VFFT_STG1_UROLL_CNT
    MACRO_CFFT_DIT2_IN_STAGE1_Q31
    .endr
    bne             t0, a3, 1b

#endif    

#if VFFT_OPT_LEVEL == 2
    mv              t1, a1
    addi            t4, x0, 32
    add             a2, a2, -2
    srl             t3, t3, 1
#endif

#if VFFT_OPT_LEVEL > 2
    # Stage 2
    mv              t0, a0
    li              t6, VFFT_RV_ISQRT2_FX
1:
    .rept VFFT_STG2_UROLL_CNT
    MACRO_CFFT_DIT2_IN_STAGE2_Q31
    .endr
    bne             t0, a3, 1b
    srli            t3, t3, 1
#endif  

#if VFFT_OPT_LEVEL == 3
    mv              t1, a1
    addi            t4, x0, 64
    add             a2, a2, -3
    srli            t3, t3, 1
#endif

3: 
    mv              t0, a0
    srli            t3, t3, 1

2:
    add             a5, t0, t4

1:
    .rept VFFT_STGX_UROLL_CNT
    MACRO_CFFT_DIT2_ILOOP_Q31
    .endr
    bne             t0, a5, 1b

    add             t0, t0, t4
    mv              t1, a1
    bne             t0, a3, 2b

    slli            t4, t4, 1
    add             a2, a2, -1
    bne             a2, x0, 3b

    lw              s0, 0(sp)
    lw              s1, 4(sp)
    lw              s2, 8(sp)
    lw              s3, 12(sp)
    lw              s4, 16(sp)
    lw              s5, 20(sp)
    addi            sp, sp, 32

    ret

#
# VCFFT_dit2_in_q31s_int(input, twiddle, stages)
#
# a0:    input                       t0:   top
# a1:    twiddle                     t1:   tw
# a2:    stages                      t2:   1
# a3:    input + 2N                  t3:   twIncr
# a4:    bottom                      t4:   bottom - top
# a5:    End of set                  t5:   scratch for q31s
#                                    t6:   1/sqrt(2)
#

.global VCFFT_dit2_in_q31s_int
VCFFT_dit2_in_q31s_int:
    # Save registers
    addi            sp, sp, -32
    sw              s0, 0(sp)
    sw              s1, 4(sp)
    sw              s2, 8(sp)
    sw              s3, 12(sp)
    sw              s4, 16(sp)
    sw              s5, 20(sp)
    li              t5, 0x80000000

    # Initialize t2, twIncr, a3
    addi            t2, x0, 1
    sll             a3, t2, a2
    slli            t3, a3, 2
    slli            a3, a3, 3
    add             a3, a0, a3

#if VFFT_OPT_LEVEL == 0
    mv              t1, a1
    addi            t4, x0, 8
    slli            t3, t3, 1
#endif

#if VFFT_OPT_LEVEL > 0
    # Stage 0
    mv              t0, a0
1:
    .rept VFFT_STG0_UROLL_CNT
    MACRO_CFFT_DIT2_IN_STAGE0_Q31S
    .endr
    bne             t0, a3, 1b

#endif

#if VFFT_OPT_LEVEL == 1
    mv              t1, a1
    addi            t4, x0, 16
    add             a2, a2, -1
#endif

#if VFFT_OPT_LEVEL > 1
    # Stage 1
    mv              t0, a0
1:    
    .rept VFFT_STG1_UROLL_CNT
    MACRO_CFFT_DIT2_IN_STAGE1_Q31S
    .endr
    bne             t0, a3, 1b
#endif    

#if VFFT_OPT_LEVEL == 2
    mv              t1, a1
    addi            t4, x0, 32
    add             a2, a2, -2
    srl             t3, t3, 1
#endif

#if VFFT_OPT_LEVEL > 2
    # Stage 2
    mv              t0, a0
    li              t6, VFFT_RV_ISQRT2_FX
1:
    .rept VFFT_STG2_UROLL_CNT
    MACRO_CFFT_DIT2_IN_STAGE2_Q31S
    .endr
    bne             t0, a3, 1b
    srli            t3, t3, 1
#endif  

#if VFFT_OPT_LEVEL == 3
    mv              t1, a1
    addi            t4, x0, 64
    add             a2, a2, -3
    srli            t3, t3, 1
#endif

3: 
    mv              t0, a0
    srli            t3, t3, 1

2:
    add             a5, t0, t4

1:
    .rept VFFT_STGX_UROLL_CNT
    MACRO_CFFT_DIT2_ILOOP_Q31S
    .endr
    bne             t0, a5, 1b

    add             t0, t0, t4
    mv              t1, a1
    bne             t0, a3, 2b

    slli            t4, t4, 1
    add             a2, a2, -1
    bne             a2, x0, 3b

    lw              s0, 0(sp)
    lw              s1, 4(sp)
    lw              s2, 8(sp)
    lw              s3, 12(sp)
    lw              s4, 16(sp)
    lw              s5, 20(sp)
    addi            sp, sp, 32

    ret
