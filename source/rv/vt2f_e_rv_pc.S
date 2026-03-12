//
// Copyright VINJEY Software Systems Pvt. Ltd, All Rights Reserved.
//
// All rights reserved. Any attempt or participation in deciphering, decoding,
// reverse engineering or in any way altering the source code is strictly
// prohibited, unless the prior written consent of VINJEY is obtained.
//
// Filename         :  vt2f_e_rv_bench.S
// Description      :  EspressIf RISC-V MCU Performance counters
// Version Number   :  1.0
//

#include <vcfg.h>

#ifdef ESP32P4 == 0

	.section ".text","ax"

// Code for setup of performance counter
.macro MACRO_E_RV_PERF_COUNTER TYPE VALUE
    .global VT2F_E_RV_PC_\TYPE\()_start
VT2F_E_RV_PC_\TYPE\()_start:
    addi            a0, x0, \VALUE
    csrwi           0x7E1, 0                     # Disable counting
    csrw            0x7E0, a0                    # Set to do appropriate count
    csrwi           0x7E2, 0                     # Clear counter
    csrwi           0x7E1, 1                     # Enable counter
    ret
.endm

//
// VT2F_E_RV_PC_stop
//     Get performance counter and stop counting
//

    .global VT2F_E_RV_PC_stop
VT2F_E_RV_PC_stop:
    csrr            a0, 0x7E2
    csrwi           0x7E1, 0                     # Clear MPCMR
    ret

// Performance Counter Start
MACRO_E_RV_PERF_COUNTER CYCLE    1
MACRO_E_RV_PERF_COUNTER INST     2
MACRO_E_RV_PERF_COUNTER LHAZARD  4
MACRO_E_RV_PERF_COUNTER JHAZARD  8
MACRO_E_RV_PERF_COUNTER IDLE     16
MACRO_E_RV_PERF_COUNTER LOAD     32
MACRO_E_RV_PERF_COUNTER STORE    64
MACRO_E_RV_PERF_COUNTER JMP      128
MACRO_E_RV_PERF_COUNTER CBR      256
MACRO_E_RV_PERF_COUNTER CBRT     512
MACRO_E_RV_PERF_COUNTER CINST    1024


#elif ESP32P4 == 1

.macro MACRO_E_RV_PERF_COUNTER TYPE VALUE VALUE1
    .global E_RV_PC_\TYPE\()_start
E_RV_PC_\TYPE\()_start:
    csrwi           0x306, \VALUE                # User mode enable
    csrwi           0x320, \VALUE                # Disable counting
    csrwi          \VALUE1, 0                    # Clear counter
    csrwi           0x320, 0x0	                 # Enable counter
    ret

#
# E_RV_PC_stop
#     Get Instruction count and stop counting
#

    .global E_RV_PC_\TYPE\()_stop
E_RV_PC_\TYPE\()_stop:
    csrr            a0, \VALUE1
    csrwi           0x320, \VALUE              	# Clear MPCMR
    ret
.endm

.macro MACRO_E_RV_PERF_EVT_COUNTER TYPE VALUE VALUE1 VALUE2 VALUE3


    .global E_RV_PC_\TYPE\()_start
E_RV_PC_\TYPE\()_start:
    addi            a0, x0, \VALUE
    li   			a1, 1
    slli 			a1, a1, \VALUE2
    csrw            0x306, a1                # User mode enable
    csrw            0x320, a1                # Disable counting
    csrw            \VALUE3, a0                # Set to do appropriate count
    csrwi           \VALUE1, 0                # Clear counter
    csrwi           0x320, 0	             # Enable counter
    ret

        .global E_RV_PC_\TYPE\()_stop
E_RV_PC_\TYPE\()_stop:
    csrr            a0, \VALUE1
    li   			a1, 1
    slli 			a1, a1, \VALUE2
    csrw            0x320, a1              	# Clear MPCMR
    ret

.endm

MACRO_E_RV_PERF_COUNTER CYCLE           1       0xB00
MACRO_E_RV_PERF_COUNTER INST            4       0xB02
MACRO_E_RV_PERF_EVT_COUNTER STORE       11      0xB0D   13  0x32D
MACRO_E_RV_PERF_EVT_COUNTER CBR         7       0xB09    9  0x329
MACRO_E_RV_PERF_EVT_COUNTER CBRT     	6       0xB08    8  0x328

#endif

