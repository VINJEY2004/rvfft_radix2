//
// Copyright VINJEY Software Systems Pvt. Ltd, All Rights Reserved.
//
// All rights reserved. Any attempt or participation in deciphering, decoding,
// reverse engineering or in any way altering the source code is strictly
// prohibited, unless the prior written consent of VINJEY is obtained.
//
// Filename         :  vt2f_e_rv_bench.c
// Description      :  Performance benchmarking for EspressIf RISC-V MCUs
// Version Number   :  1.0
//

#include <vcfg.h>
#include <vfft.h>

//
// Functions for starting various performance counters
//

void VT2F_E_RV_PC_CYCLE_start();
void VT2F_E_RV_PC_INST_start();
void VT2F_E_RV_PC_LHAZARD_start();
void VT2F_E_RV_PC_JHAZARD_start();
void VT2F_E_RV_PC_LOAD_start();
void VT2F_E_RV_PC_STORE_start();
void VT2F_E_RV_PC_JMP_start();
void VT2F_E_RV_PC_CBR_start();
void VT2F_E_RV_PC_CBRT_start();
void VT2F_E_RV_PC_CINST_start();

// Function to stop the performance counter
vuint32 VT2F_E_RV_PC_stop();

// Function pointer to start the performance counter
typedef void (*VT2F_E_RV_PC_startFxn)();

//
// Table of function pointers to start performance counters
//

VT2F_E_RV_PC_startFxn PC_fxns[] = {
    VT2F_E_RV_PC_CYCLE_start,                         // Cycles count 
    VT2F_E_RV_PC_INST_start,                          // Instructions count    
    VT2F_E_RV_PC_LHAZARD_start,                       // Load Hazard
    VT2F_E_RV_PC_JHAZARD_start,                       // Jump Hazard
    VT2F_E_RV_PC_LOAD_start,                          // Load count
    VT2F_E_RV_PC_STORE_start,                         // Store count
    VT2F_E_RV_PC_JMP_start,                           // Jump count
    VT2F_E_RV_PC_CBR_start,                           // Conditional branches count 
    VT2F_E_RV_PC_CBRT_start,                          // Conditional branches taken count
    VT2F_E_RV_PC_CINST_start                          // Compressed instructions count
};

//
// VT2F_E_RV_PCNT_start
//     Start the performance counter 
//

void VT2F_E_RV_PCNT_start(VFFT_PerfCounter pc)
{
    PC_fxns[pc]();
}

//
// VT2F_E_RV_PCNT_stop
//     Stop the performance counter
//

vuint32 VT2F_E_RV_PCNT_stop()
{
    return VT2F_E_RV_PC_stop();
}
