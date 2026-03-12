//
// Copyright VINJEY Software Systems Pvt. Ltd, All Rights Reserved.
//
// All rights reserved. Any attempt or participation in deciphering, decoding,
// reverse engineering or in any way altering the source code is strictly
// prohibited, unless the prior written consent of VINJEY is obtained.
//
// Filename         :  vt2f_acctest.c
// Description      :  Simulation test program for testing FFT Numerical Stability
// Version Number   :  1.0
//
//
//

#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#include"vfft.h"


// Macro to convert fixed point to floating point
#define VFFT_TO_FLT(x, q)                             ((vfloat64)(x) / ((long long)1 << q))
// Shift for scaling
#define VFFT_scale(a, b)                             ((a) >> (b))

//
// Data types
//

typedef unsigned short vuint16;
typedef int vq31;
typedef long long vint64;
typedef float vfloat32;
typedef double vfloat64;


//Input buffer
vq31 fft_in_q31[2 * VFFT_MAX_FFT_SIZE], fft_in_q31s[2 * VFFT_MAX_FFT_SIZE];

// Lookup table for bit reversal
vuint16 bitRev[VFFT_MAX_BREV_SIZE/2];

// Twiddle buffer
vq31 tw_q31[3 * VFFT_MAX_FFT_SIZE];
vfloat64 tw_f32[3 * VFFT_MAX_FFT_SIZE];

typedef struct {
    vfloat64 signal_power;        //Ref Signal Power
    vfloat64 snr;                 //Signal - Noise Power
    vfloat64 snr_db;              //Signal - Noise Power in db scale
    vfloat64 mse;                 //Mean square error 
    vfloat64 errrms;              //Root Mean Square error for noise signal
    vfloat64 resrms;              //Root Mean Square error for reference result signal
} AccuracyMetrics;

AccuracyMetrics AccuracyMeasure(vfloat64 *fout_fix, vfloat64 *fout_ref, vfloat64 *finp, int N)
{
    AccuracyMetrics Acc = {0};   
    vfloat64 er, ei, signal_power = 0;    

    for(int i = 0; i < N; i++)
        {
        er = fout_fix[2*i]   - fout_ref[2*i];
        ei = fout_fix[2*i+1] - fout_ref[2*i+1];

        Acc.mse  += er*er + ei*ei;
        signal_power += fout_ref[2*i]*fout_ref[2*i] + fout_ref[2*i+1]*fout_ref[2*i+1];
        }

    Acc.mse  /= N;  
    Acc.errrms  = sqrt(Acc.mse); 
    signal_power /= N;  
    Acc.resrms = (vfloat64)sqrt(signal_power/2.0);    
    Acc.snr    = Acc.mse/ signal_power;    
    Acc.snr_db = 10 * log10(signal_power / Acc.mse);
    return Acc;
}

void main()
{
    vq31 *inpQ31, *inpQ31s;
    vfloat64 NSR, MSE, NSR_db;   
    int i, brevSz, B, SB, trials, N; 
    AccuracyMetrics AccQ31, AccQ31s = {0};              
    vfloat64 finp[2*VFFT_MAX_FFT_SIZE], foutq31[2*VFFT_MAX_FFT_SIZE], foutq31s[2*VFFT_MAX_FFT_SIZE], ftmp[2*VFFT_MAX_FFT_SIZE];    

    trials = 100;

    for (N = 16; N <= VFFT_MAX_FFT_SIZE; N <<= 1)
        {  
        B = 31 - VFFT_ilog2(N);
        SB = 31;
      
        for(int t = 0; t < trials; t++)
            {
            for(i = 0; i < N; i++)
                {      
                vfloat64 re, img;
                re = (vfloat64)rand();
                img = (vfloat64)rand();  

                finp[2*i]  = (vfloat64)cos((2 * M_PI * i)/N);
                finp[2*i+1] = (vfloat64)sin((2 * M_PI * i)/N);                  
                }

            inpQ31 = (vq31 *)fft_in_q31;
            inpQ31s  = (vq31 *)fft_in_q31s;        
        
//Conversion Float to Fixed point 
            for(i = 0; i < N; i++)
                {
                inpQ31[2*i] = VFFT_TO_FIX(finp[2*i], B);
                inpQ31[2*i+1] = VFFT_TO_FIX(finp[2*i+1], B);  

                inpQ31s[2*i] = VFFT_TO_FIX(finp[2*i], SB);
                inpQ31s[2*i+1] = VFFT_TO_FIX(finp[2*i+1], SB);     
                }

            brevSz = VFFT_genBitRevTab(bitRev, N);                 

            VFFT_genTwiddle2_q31(tw_q31, N);
 
//Unscaled Fixed FFT Q31   
            VCFFT_dit2_in_q31(inpQ31, tw_q31, bitRev, brevSz, N); 
        
//Scaled Fixed FFT Q31s            
            VCFFT_dit2_in_q31s(inpQ31s, tw_q31, bitRev, brevSz, N);    

//Reference output for FFT (Double precison FFT)      
            VFFT_genTwiddle2_f64(tw_f32, N);
            VCFFT_dit2_in_f64(finp, tw_f32, bitRev, brevSz, N);       

//Conversion Fixed to Floating point 
            for(i = 0; i < N; i++)
                {  
                foutq31[2*i] = VFFT_TO_FLT(inpQ31[2*i], B);
                foutq31[2*i+1] = VFFT_TO_FLT(inpQ31[2*i+1], B);                
                
                foutq31s[2*i] = VFFT_TO_FLT(inpQ31s[2*i], B);
                foutq31s[2*i+1] = VFFT_TO_FLT(inpQ31s[2*i+1], B);                      
                }                  
        
        //vfloat64 precision and unscaled Fixed point FFT
            AccuracyMetrics res = AccuracyMeasure(finp, foutq31, ftmp, N);            
            AccQ31.snr  += res.snr;
            AccQ31.mse += res.mse;
            AccQ31.snr_db += res.snr_db;
            AccQ31.errrms += res.errrms;
            AccQ31.resrms += res.resrms;          

            //vfloat64 precision and scaled Fixed point FFT
            res = AccuracyMeasure(finp, foutq31s, ftmp, N);
            AccQ31s.snr  += res.snr;
            AccQ31s.mse += res.mse;
            AccQ31s.snr_db += res.snr_db;
            AccQ31s.errrms += res.errrms;
            AccQ31s.resrms += res.resrms;
                                  
        }

        AccQ31.snr /= trials;
        AccQ31.mse /= trials;
        AccQ31.snr_db /= trials;
        AccQ31.errrms /= trials;
        AccQ31.resrms /= trials;

        AccQ31s.snr /= trials;
        AccQ31s.mse /= trials;
        AccQ31s.snr_db /= trials;
        AccQ31s.errrms /= trials;
        AccQ31s.resrms /= trials;

//Oppenhiem Theoritical Measures 

        NSR      = (vfloat64)N * N * pow(2.0, -2.0 * 31);
        NSR_db = 20.0 * log10(N) - 6.0206 * 31;             

        printf("***********************************************************************\n");
        printf("N:  %d \n", N);
        printf("unscaled FFT\n");
        printf("Theoretical SNR (db)  : %f\n", fabs(NSR_db));           
        printf("Practical SNR (db)    : %f\n", AccQ31.snr_db);             

        NSR = (vfloat64)4 * N * pow(2.0, -2.0 * 31);
        NSR_db = 10.0 * log10(4.0 * N) - 6.0206 * 31;         

        printf("scaled FFT\n");  
        printf("Theoretical SNR (db)  : %f\n", fabs(NSR_db));                   
        printf("Practical SNR (db)    : %f\n", AccQ31s.snr_db);        
        printf("***********************************************************************\n"); 
        }
}
