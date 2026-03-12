#
# Copyright VINJEY Software Systems Pvt. Ltd, All Rights Reserved.
#
# All rights reserved. Any attempt or participation in deciphering, decoding,
# reverse engineering or in any way altering the source code is strictly
# prohibited, unless the prior written consent of VINJEY is obtained.
#
# Filename         :  vt2f_fft_rv_f32_asm.S
# Description      :  FFT Implementation for RISC-V CPU
# Version Number   :  1.0
#

#include "vcfg.h"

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

.macro MACRO_CFFT_DIT2_IN_STAGE0_F64
    fld             ft0, (t0)
    fld             ft1, 8(t0)
    fld             ft2, 16(t0)
    fld             ft3, 24(t0)

    fadd.d          ft4, ft0, ft2 
    fadd.d          ft5, ft1, ft3 
    fsd             ft4, (t0)
    fsd             ft5, 8(t0)

    fsub.d          ft4, ft0, ft2 
    fsub.d          ft5, ft1, ft3 
    fsd             ft4, 16(t0)
    fsd             ft5, 24(t0)

    addi            t0, t0, 32
.endm

//worst case for RISCV Pipeline
.macro MACRO_CFFT_DIT2_IN_STAGE0_F32_WST
    flw             ft0, (t0)
    flw             ft1, 8(t0)

    fadd.s          ft2, ft0, ft1 
    fsw             ft2, (t0)  

    fsub.s          ft0, ft0, ft1 
    fsw             ft0, 8(t0) 
 
    flw             ft0, 4(t0)
    flw             ft1, 12(t0)

    fadd.s          ft2, ft0, ft1
    fsw             ft2, 4(t0)

    fsub.s          ft0, ft0, ft1
    fsw             ft0, 12(t0)

    addi            t0, t0, 16
.endm

//best case tunned for RISCV Pipeline
.macro MACRO_CFFT_DIT2_IN_STAGE0_F32
    flw             ft0, (t0)
    flw             ft1, 8(t0)

    flw             ft2, 4(t0)
    fadd.s          ft4, ft0, ft1 

    flw             ft3, 12(t0)
    fsub.s          ft0, ft0, ft1 

    fsw             ft4, (t0)   
    fadd.s          ft4, ft2, ft3 

    fsw             ft0, 8(t0) 
    fsub.s          ft2, ft2, ft3

    fsw             ft4, 4(t0)
    fsw             ft2, 12(t0)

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

.macro MACRO_CFFT_DIT2_IN_STAGE1_F64
    # Bfy 0
    fld             ft0, (t0)
    fld             ft1, 8(t0)
    fld             ft2, 32(t0)
    fld             ft3, 40(t0)

    fadd.d          ft4, ft0, ft2 
    fadd.d          ft5, ft1, ft3 
    fsd             ft4, (t0)
    fsd             ft5, 8(t0)

    fsub.d          ft4, ft0, ft2 
    fsub.d          ft5, ft1, ft3 
    fsd             ft4, 32(t0)
    fsd             ft5, 40(t0)

    # Bfy 1
    fld             ft0, 16(t0)
    fld             ft1, 24(t0)
    fld             ft2, 48(t0)
    fld             ft3, 56(t0)

    fadd.d          ft4, ft0, ft3
    fsub.d          ft5, ft1, ft2
    fsd             ft4, 16(t0)
    fsd             ft5, 24(t0)

    fsub.d          ft4, ft0, ft3
    fadd.d          ft5, ft1, ft2
    fsd             ft4, 48(t0)
    fsd             ft5, 56(t0)

    addi            t0, t0, 64
.endm

//worst case for RISCV Pipeline
.macro MACRO_CFFT_DIT2_IN_STAGE1_F32_WST
    # Bfy 0
    flw             ft0, (t0)
    flw             ft1, 16(t0)
    
    fadd.s          ft2, ft0, ft1 
    fsw             ft2, (t0)

    fsub.s          ft2, ft0, ft1 
    fsw             ft2, 16(t0)

    flw             ft0, 4(t0)
    flw             ft1, 20(t0)

    fadd.s          ft2, ft0, ft1 
    fsw             ft2, 4(t0)

    fsub.s          ft2, ft0, ft1 
    fsw             ft2, 20(t0)

    # Bfy 1    
    flw             ft0, 8(t0)
    flw             ft1, 28(t0)

    fadd.s          ft2, ft0, ft1
    fsw             ft2, 8(t0)

    flw             ft2, 24(t0)

    fsub.s          ft0, ft0, ft1
    fsw             ft0, 24(t0)

    flw             ft0, 12(t0)

    fsub.s          ft1, ft0, ft2
    fsw             ft1, 12(t0)

    fadd.s          ft1, ft0, ft2
    fsw             ft1, 28(t0)
    
    addi            t0, t0, 32
.endm

//best case tunned for RISCV Pipeline
.macro MACRO_CFFT_DIT2_IN_STAGE1_F32
    # Bfy 0
    flw             ft0, (t0)
    flw             ft1, 16(t0)

    flw             ft2, 4(t0)
    fadd.s          ft4, ft0, ft1 

    flw             ft3, 20(t0)
    fsub.s          ft0, ft0, ft1 

    fsw             ft4, (t0)   
    fadd.s          ft4, ft2, ft3 

    fsw             ft0, 16(t0) 
    fsub.s          ft2, ft2, ft3

    fsw             ft4, 4(t0)
    fsw             ft2, 20(t0)

    # Bfy 1
    flw             ft0, 8(t0)
    flw             ft1, 28(t0)

    flw             ft2, 12(t0)
    fadd.s          ft4, ft0, ft1 

    flw             ft3, 24(t0)
    fsub.s          ft0, ft0, ft1 

    fsw             ft4, 8(t0)   
    fsub.s          ft4, ft2, ft3 

    fsw             ft0, 24(t0) 
    fadd.s          ft2, ft2, ft3

    fsw             ft4, 12(t0)
    fsw             ft2, 28(t0)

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

.macro MACRO_CFFT_DIT2_IN_STAGE2_F64
    # Bfy 0
    fld             ft0, (t0)
    fld             ft1, 8(t0)
    fld             ft2, 64(t0)
    fld             ft3, 72(t0)

    fadd.d          ft4, ft0, ft2 
    fadd.d          ft5, ft1, ft3 
    fsd             ft4, (t0)
    fsd             ft5, 8(t0)

    fsub.d          ft4, ft0, ft2 
    fsub.d          ft5, ft1, ft3 
    fsd             ft4, 64(t0)
    fsd             ft5, 72(t0)

    # Bfy 1
    fld             ft0, 80(t0)
    fld             ft1, 88(t0)

    fadd.d          ft2, ft0, ft1
    fsub.d          ft3, ft1, ft0

    fld             ft0, 16(t0)
    fld             ft1, 24(t0)

    fmadd.d         ft4, ft2, ft6, ft0
    fmadd.d         ft5, ft3, ft6, ft1
    fsd             ft4, 16(t0)
    fsd             ft5, 24(t0)

    fnmsub.d        ft4, ft2, ft6, ft0
    fnmsub.d        ft5, ft3, ft6, ft1
    fsd             ft4, 80(t0)
    fsd             ft5, 88(t0)

    # Bfy 2
    fld             ft0, 32(t0)
    fld             ft1, 40(t0)
    fld             ft2, 96(t0)
    fld             ft3, 104(t0)

    fadd.d          ft4, ft0, ft3 
    fsub.d          ft5, ft1, ft2 
    fsd             ft4, 32(t0)
    fsd             ft5, 40(t0)

    fsub.d          ft4, ft0, ft3 
    fadd.d          ft5, ft1, ft2 
    fsd             ft4, 96(t0)
    fsd             ft5, 104(t0)

    # Bfy 3
    fld             ft0, 112(t0)
    fld             ft1, 120(t0)

    fsub.d          ft2, ft1, ft0
    fadd.d          ft3, ft0, ft1

    fld             ft0, 48(t0)
    fld             ft1, 56(t0)

    fmadd.d         ft4, ft2, ft6, ft0
    fnmsub.d        ft5, ft3, ft6, ft1
    fsd             ft4, 48(t0)
    fsd             ft5, 56(t0)

    fnmsub.d        ft4, ft2, ft6, ft0
    fmadd.d         ft5, ft3, ft6, ft1
    fsd             ft4, 112(t0)
    fsd             ft5, 120(t0)

    # Update top
    addi            t0, t0, 128
.endm


//worst case for RISCV Pipeline
.macro MACRO_CFFT_DIT2_IN_STAGE2_F32_WST
    # Bfy 0
    flw             ft0, (t0)
    flw             ft1, 32(t0)

    fadd.s          ft2, ft0, ft1 
    fsw             ft2, (t0)  

    fsub.s          ft0, ft0, ft1 
    fsw             ft0, 32(t0) 
 
    flw             ft0, 4(t0)
    flw             ft1, 36(t0)

    fadd.s          ft2, ft0, ft1
    fsw             ft2, 4(t0)

    fsub.s          ft0, ft0, ft1
    fsw             ft0, 36(t0)

    # Bfy 1
    flw             ft0, 40(t0)
    flw             ft1, 44(t0)

    fadd.s          ft2, ft0, ft1
    fsub.s          ft3, ft1, ft0

    flw             ft1, 8(t0)
    
    fmadd.s         ft0, ft2, ft6, ft1
    fsw             ft0, 8(t0)

    fnmsub.s        ft0, ft2, ft6, ft1
    fsw             ft0, 40(t0)

    flw             ft1, 12(t0)

    fmadd.s         ft0, ft3, ft6, ft1
    fsw             ft0, 12(t0)

    fnmsub.s        ft0, ft3, ft6, ft1
    fsw             ft0, 44(t0)

    # Bfy 2
    flw             ft0, 16(t0)
    flw             ft1, 52(t0)

    fadd.s          ft2, ft0, ft1 
    fsw             ft2, 16(t0)  

    flw             ft2, 48(t0)

    fsub.s          ft0, ft0, ft1 
    fsw             ft0, 48(t0) 
 
    flw             ft0, 20(t0)

    fadd.s          ft1, ft0, ft2
    fsw             ft1, 52(t0)

    fsub.s          ft1, ft0, ft2
    fsw             ft1, 20(t0)

    # Bfy 3
    flw             ft0, 56(t0)
    flw             ft1, 60(t0)

    fsub.s          ft2, ft1, ft0
    fadd.s          ft3, ft0, ft1

    flw             ft0, 24(t0)

    fmadd.s         ft1, ft2, ft6, ft0
    fsw             ft1, 24(t0)

    fnmsub.s        ft1, ft2, ft6, ft0
    fsw             ft1, 56(t0)

    flw             ft0, 28(t0)

    fnmsub.s        ft1, ft3, ft6, ft0
    fsw             ft1, 28(t0)

    fmadd.s         ft1, ft3, ft6, ft0
    fsw             ft1, 60(t0)

    # Update top
    addi            t0, t0, 64
.endm

//best case tunned for RISCV Pipeline
.macro MACRO_CFFT_DIT2_IN_STAGE2_F32
    # Bfy 0
    flw             ft0, (t0)
    flw             ft1, 32(t0)

    flw             ft2, 4(t0)
    fadd.s          ft4, ft0, ft1 

    flw             ft3, 36(t0)
    fsub.s          ft0, ft0, ft1 

    fsw             ft4, (t0)   
    fadd.s          ft4, ft2, ft3 

    fsw             ft0, 32(t0) 
    fsub.s          ft2, ft2, ft3

    fsw             ft4, 4(t0)
    fsw             ft2, 36(t0)

    # Bfy 1
    flw             ft0, 40(t0)
    flw             ft1, 44(t0)
    flw             ft2, 8(t0)
    
    fadd.s          ft3, ft0, ft1
    fsub.s          ft4, ft1, ft0
    
    flw             ft1, 12(t0)
    
    fmadd.s         ft0, ft3, ft6, ft2
    fnmsub.s        ft3, ft3, ft6, ft2
    
    fsw             ft0, 8(t0)
    
    fmadd.s         ft2, ft4, ft6, ft1
    fnmsub.s        ft4, ft4, ft6, ft1
    
    fsw             ft3, 40(t0)
    fsw             ft2, 12(t0)
    fsw             ft4, 44(t0)

    # Bfy 2
    flw             ft0, 16(t0)
    flw             ft1, 52(t0)

    flw             ft2, 20(t0)
    fadd.s          ft4, ft0, ft1 

    flw             ft3, 48(t0)
    fsub.s          ft0, ft0, ft1 

    fsw             ft4, 16(t0)   
    fsub.s          ft4, ft2, ft3 

    fsw             ft0, 48(t0) 
    fadd.s          ft2, ft2, ft3

    fsw             ft4, 20(t0)
    fsw             ft2, 52(t0)

    # Bfy 3
    flw             ft0, 56(t0)
    flw             ft1, 60(t0)
    flw             ft2, 24(t0)

    fsub.s          ft3, ft1, ft0
    fadd.s          ft4, ft0, ft1

    flw             ft1, 28(t0)

    fmadd.s         ft0, ft3, ft6, ft2
    fnmsub.s        ft3, ft3, ft6, ft2

    fsw             ft0, 24(t0)

    fnmsub.s        ft2, ft4, ft6, ft1
    fmadd.s         ft4, ft4, ft6, ft1

    fsw             ft3, 56(t0)
    fsw             ft2, 28(t0)
    fsw             ft4, 60(t0)

    # Update top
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

.macro MACRO_CFFT_DIT2_ILOOP_F64
    # Loading inputs for butterfly
    fld             ft0, (t0)
    fld             ft1, 8(t0)
    add             a4, t0, t4
    fld             ft2, (a4)
    fld             ft3, 8(a4) 
    fld             ft4, (t1) 
    fld             ft5, 8(t1) 

    # tmp = bre * tre - bim * tim;          
    # bim = bre * tim + bim * tre;
    fmul.d          ft9, ft3, ft5 
    fmul.d          ft10, ft2, ft5 
    fmsub.d         ft8, ft2, ft4, ft9
    fmadd.d         ft9, ft3, ft4, ft10
     
    # Compute and store top
    fadd.d          ft6, ft0, ft8
    fadd.d          ft7, ft1, ft9
    fsd             ft6, (t0)
    fsd             ft7, 8(t0)

    # Compute and store bottom
    fsub.d          ft2, ft0, ft8
    fsub.d          ft3, ft1, ft9
    fsd             ft2, (a4)
    fsd             ft3, 8(a4)

    add             t1, t1, t3
    addi            t0, t0, 16
.endm

//worst case for RISCV Pipeline
.macro MACRO_CFFT_DIT2_ILOOP_F32_WST
    add             a4, t0, t4 
    flw             ft0, 4(a4)    
    flw             ft1, 4(t1)    

    # tmp = bre * tre - bim * tim;          
    # bim = bre * tim + bim * tre;

    fmul.s          ft3, ft0, ft1

    flw             ft2, (a4)     
    fmul.s          ft4, ft2, ft1 
    
    flw             ft1, (t1) 
    fmsub.s         ft3, ft2, ft1, ft3

    fmadd.s         ft4, ft0, ft1, ft4

    flw             ft0, (t0)   
    fadd.s          ft2, ft0, ft3
    fsw             ft2, (t0)

    fsub.s          ft2, ft0, ft3
    fsw             ft2, (a4)

    flw             ft1, 4(t0)   
    fadd.s          ft2, ft1, ft4
    fsw             ft2, 4(t0)

    fsub.s          ft2, ft1, ft4
    fsw             ft2, 4(a4)

    add             t1, t1, t3
    addi            t0, t0, 8
.endm

//best case tunned for RISCV Pipeline
.macro MACRO_CFFT_DIT2_ILOOP_F32
# Loading inputs for butterfly
    add             a4, t0, t4
    flw             ft0, 4(a4) 
    flw             ft1, 4(t1) 
    flw             ft2, (a4)
    fmul.s          ft4, ft0, ft1 
    flw             ft3, (t1) 
    fmul.s          ft1, ft2, ft1

    fmsub.s         ft2, ft2, ft3, ft4
    flw             ft4, (t0)
    fmadd.s         ft3, ft0, ft3, ft1
    flw             ft1, 4(t0)
     
    # Compute and store top
    fadd.s          ft0, ft4, ft2
    fsub.s          ft2, ft4, ft2
    fsw             ft0, (t0)
    fsw             ft2, (a4)

    # Compute and store bottom
    fadd.s          ft0, ft1, ft3
    fsub.s          ft2, ft1, ft3
    fsw             ft0, 4(t0)
    fsw             ft2, 4(a4)

    add             t1, t1, t3
    addi            t0, t0, 8
.endm

#
# VCFFT_dit2_in_f64_int(input, twiddle, stages)
#
# a0:    input                       t0:   top
# a1:    twiddle                     t1:   tw
# a2:    stages                      t2:   1
# a3:    input + 2N                  t3:   twIncr
# a4:    bottom                      t4:   bottom - top
# a5:    End of set                  
#

    .section ".fftCode", "ax"

.global VCFFT_dit2_in_f64_int
VCFFT_dit2_in_f64_int:
    # Initialize t2, twIncr, a3
    addi            t2, x0, 1
    sll             a3, t2, a2
    slli            t3, a3, 3
    slli            a3, a3, 4
    add             a3, a0, a3


#if VFFT_OPT_LEVEL == 0
    mv              t1, a1
    addi            t4, x0, 16
    sll             t3, t3, 1
#endif

#if VFFT_OPT_LEVEL > 0
    # Stage 0
    mv              t0, a0
stg0_loop:
    MACRO_CFFT_DIT2_IN_STAGE0_F64
#if VFFT_STG0_UROLL_CNT >= 2
    MACRO_CFFT_DIT2_IN_STAGE0_F64
#endif        
#if VFFT_STG0_UROLL_CNT >= 4
    MACRO_CFFT_DIT2_IN_STAGE0_F64
    MACRO_CFFT_DIT2_IN_STAGE0_F64
#endif        
#if VFFT_STG0_UROLL_CNT == 8
    MACRO_CFFT_DIT2_IN_STAGE0_F64
    MACRO_CFFT_DIT2_IN_STAGE0_F64
    MACRO_CFFT_DIT2_IN_STAGE0_F64
    MACRO_CFFT_DIT2_IN_STAGE0_F64
#endif
    bne             t0, a3, stg0_loop
#endif    

#if VFFT_OPT_LEVEL == 1
    mv              t1, a1
    addi            t4, x0, 32
    add             a2, a2, -1
#endif

#if VFFT_OPT_LEVEL > 1
    # Stage 1
    mv              t0, a0
stg1_loop:
    MACRO_CFFT_DIT2_IN_STAGE1_F64
#if VFFT_STG1_UROLL_CNT >= 2
    MACRO_CFFT_DIT2_IN_STAGE1_F64
#endif        
#if VFFT_STG1_UROLL_CNT >= 4
    MACRO_CFFT_DIT2_IN_STAGE1_F64
    MACRO_CFFT_DIT2_IN_STAGE1_F64
#endif        
#if VFFT_STG1_UROLL_CNT == 8
    MACRO_CFFT_DIT2_IN_STAGE1_F64
    MACRO_CFFT_DIT2_IN_STAGE1_F64
    MACRO_CFFT_DIT2_IN_STAGE1_F64
    MACRO_CFFT_DIT2_IN_STAGE1_F64
#endif
    bne             t0, a3, stg1_loop
#endif    

#if VFFT_OPT_LEVEL == 2
    mv              t1, a1
    addi            t4, x0, 64
    add             a2, a2, -2
    srl             t3, t3, 1
#endif

#if VFFT_OPT_LEVEL > 2
    # Stage 2
    mv              t0, a0

    # Load sqrt(1/2) value
    lui             t5, %hi(VFFT_RV_ISQRT2D)
    fld             ft6, %lo(VFFT_RV_ISQRT2D)(t5)
stg2_loop:
    MACRO_CFFT_DIT2_IN_STAGE2_F64
#if VFFT_STG2_UROLL_CNT >= 2
    MACRO_CFFT_DIT2_IN_STAGE2_F64
#endif        
#if VFFT_STG2_UROLL_CNT >= 4
    MACRO_CFFT_DIT2_IN_STAGE2_F64
    MACRO_CFFT_DIT2_IN_STAGE2_F64
#endif        
#if VFFT_STG2_UROLL_CNT == 8
    MACRO_CFFT_DIT2_IN_STAGE2_F64
    MACRO_CFFT_DIT2_IN_STAGE2_F64
    MACRO_CFFT_DIT2_IN_STAGE2_F64
    MACRO_CFFT_DIT2_IN_STAGE2_F64
#endif
    bne             t0, a3, stg2_loop
    srl             t3,t3,1
#endif  

#if VFFT_OPT_LEVEL == 3
    mv              t1, a1
    addi            t4, x0, 128
    add             a2, a2, -3
    srl             t3, t3, 1
#endif

stg_loop: 
    mv              t0, a0
    srl             t3, t3, 1

set_loop:
    add             a5, t0, t4

bfy_loop:
    MACRO_CFFT_DIT2_ILOOP_F64
#if VFFT_STGX_UROLL_CNT >= 2
    MACRO_CFFT_DIT2_ILOOP_F64
#endif        
#if VFFT_STGX_UROLL_CNT >= 4
    MACRO_CFFT_DIT2_ILOOP_F64
    MACRO_CFFT_DIT2_ILOOP_F64
#endif        
#if VFFT_STGX_UROLL_CNT == 8
    MACRO_CFFT_DIT2_ILOOP_F64
    MACRO_CFFT_DIT2_ILOOP_F64
    MACRO_CFFT_DIT2_ILOOP_F64
    MACRO_CFFT_DIT2_ILOOP_F64
#endif
    bne             t0, a5, bfy_loop

    add             t0, t0, t4
    mv              t1, a1
    bne             t0, a3, set_loop

    add             a2, a2, -1
    sll             t4, t4, 1
    bne             a2, x0, stg_loop
    ret

#
# VCFFT_dit2_in_f32_int(input, twiddle, stages)
#
# a0:    input                       t0:   top
# a1:    twiddle                     t1:   tw
# a2:    stages                      t2:   1
# a3:    input + 2N                  t3:   twIncr
# a4:    bottom                      t4:   bottom - top
# a5:    End of set                  
#

.global VCFFT_dit2_in_f32_int
VCFFT_dit2_in_f32_int:
    # Initialize t2, twIncr, a3
    addi            t2, x0, 1
    sll             a3, t2, a2
    slli            t3, a3, 2
    slli            a3, a3, 3
    add             a3, a0, a3

#if VFFT_OPT_LEVEL == 0
    mv              t1, a1
    addi            t4, x0, 8
    sll             t3, t3, 1
#endif

#if VFFT_OPT_LEVEL > 0
    # Stage 0
    mv              t0, a0
1:
    MACRO_CFFT_DIT2_IN_STAGE0_F32
#if VFFT_STG0_UROLL_CNT >= 2
    MACRO_CFFT_DIT2_IN_STAGE0_F32
#endif        
#if VFFT_STG0_UROLL_CNT >= 4
    MACRO_CFFT_DIT2_IN_STAGE0_F32
    MACRO_CFFT_DIT2_IN_STAGE0_F32
#endif        
#if VFFT_STG0_UROLL_CNT == 8
    MACRO_CFFT_DIT2_IN_STAGE0_F32
    MACRO_CFFT_DIT2_IN_STAGE0_F32
    MACRO_CFFT_DIT2_IN_STAGE0_F32
    MACRO_CFFT_DIT2_IN_STAGE0_F32
#endif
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
    MACRO_CFFT_DIT2_IN_STAGE1_F32
#if VFFT_STG1_UROLL_CNT >= 2
    MACRO_CFFT_DIT2_IN_STAGE1_F32
#endif        
#if VFFT_STG1_UROLL_CNT >= 4
    MACRO_CFFT_DIT2_IN_STAGE1_F32
    MACRO_CFFT_DIT2_IN_STAGE1_F32
#endif        
#if VFFT_STG1_UROLL_CNT == 8
    MACRO_CFFT_DIT2_IN_STAGE1_F32
    MACRO_CFFT_DIT2_IN_STAGE1_F32
    MACRO_CFFT_DIT2_IN_STAGE1_F32
    MACRO_CFFT_DIT2_IN_STAGE1_F32
#endif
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

    # Load sqrt(1/2) value
    lui             t5, %hi(VFFT_RV_ISQRT2F)
    flw             ft6, %lo(VFFT_RV_ISQRT2F)(t5)
1:
    MACRO_CFFT_DIT2_IN_STAGE2_F32
#if VFFT_STG2_UROLL_CNT >= 2
    MACRO_CFFT_DIT2_IN_STAGE2_F32
#endif        
#if VFFT_STG2_UROLL_CNT >= 4
    MACRO_CFFT_DIT2_IN_STAGE2_F32
    MACRO_CFFT_DIT2_IN_STAGE2_F32
#endif        
#if VFFT_STG2_UROLL_CNT == 8
    MACRO_CFFT_DIT2_IN_STAGE2_F32
    MACRO_CFFT_DIT2_IN_STAGE2_F32
    MACRO_CFFT_DIT2_IN_STAGE2_F32
    MACRO_CFFT_DIT2_IN_STAGE2_F32
#endif
    bne             t0, a3, 1b
    srl             t3, t3, 1
#endif  

#if VFFT_OPT_LEVEL == 3
    mv              t1, a1
    addi            t4, x0, 64
    add             a2, a2, -3
    srl             t3, t3, 1
#endif

3: 
    mv              t0, a0
    srli            t3, t3, 1

2:
    add             a5, t0, t4

1:
    MACRO_CFFT_DIT2_ILOOP_F32
#if VFFT_STGX_UROLL_CNT >= 2
    MACRO_CFFT_DIT2_ILOOP_F32
#endif        
#if VFFT_STGX_UROLL_CNT >= 4
    MACRO_CFFT_DIT2_ILOOP_F32
    MACRO_CFFT_DIT2_ILOOP_F32
#endif        
#if VFFT_STGX_UROLL_CNT == 8
    MACRO_CFFT_DIT2_ILOOP_F32
    MACRO_CFFT_DIT2_ILOOP_F32
    MACRO_CFFT_DIT2_ILOOP_F32
    MACRO_CFFT_DIT2_ILOOP_F32
#endif
    bne             t0, a5, 1b

    add             t0, t0, t4
    mv              t1, a1
    bne             t0, a3, 2b

    add             a2, a2, -1
    sll             t4, t4, 1
    bne             a2, x0, 3b

    ret

.data
VFFT_RV_ISQRT2F:
    .float 0.70710678118654752440084436210485

VFFT_RV_ISQRT2D:
    .double 0.70710678118654752440084436210485
