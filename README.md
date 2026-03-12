## Overview

This project implements a **Radix-2 Fast Fourier Transform (FFT)** optimized for
Espressif RISC-V microcontrollers:

- ESP32C2
- ESP32C3
- ESP32C6
- ESP32H2
- ESP32P4

The implementation focuses on improving performance by considering:

- RISC-V ISA characteristics
- Processor micro-architecture pipeline behavior
- Efficient instruction scheduling and loop unrolling
- Radix-2 algorithm variations:
  - In-place FFT
  - Out-of-place FFT (with additional buffer)
  - IN3 variant (3 multiplications + 3 additions instead of 4 multiplications + 2 additions)
  - INS variant (inner set-loop instead of butterfly loop)
- Custom Radix-2 stages to reduce:
  - data movement
  - arithmetic complexity
  - control overhead

Both **floating-point** and **fixed-point** implementations are available.

For fixed-point FFT:

- **Q31** → Unscaled FFT
- **Q31s** → Scaled FFT (scaling applied at each stage)

Numerical accuracy measurements (both theoretical and practical) are provided for the Q31 and Q31s implementations.  
The theoretical analysis follows the numerical error growth model described in Oppenheim and Schafer.

## Results

Performance measurements were collected using performance counter based benchmarking on ESP32C3 hardware.

unscaled Fixed point FFT results (Q31) on ESP32C3:

| FFT Size | Accuracy 0 SQNR | Cycles | Accuracy 1 SQNR | Cycles | Accuracy 2 SQNR | Cycles |
|----------|-----------------|--------|-----------------|--------|-----------------|--------|
| 16       | 145.65          | 4638   | 151.67          | 4899   | 153.01          | 2585   |
| 32       | 138.47          | 3384   | 146.30          | 6936   | 150.51          | 5304   |
| 64       | 134.26          | 9612   | 141.73          | 14537  | 146.99          | 14431  |
| 128      | 126.71          | 24155  | 135.91          | 29608  | 141.34          | 32392  |
| 256      | 114.95          | 54379  | 122.38          | 65513  | 130.96          | 75391  |
| 512      | 109.00          | 114951 | 116.36          | 142676 | 129.30          | 167732 |
| 1024     | 102.73          | 252808 | 110.41          | 314069 | 125.29          | 373099 |


Accuracy 0: MSB multiplication
Accuracy 1: Q31 Multiplication using tructation 
Accuracy 1: Q31 Multiplication using rounding

Scaled Fixed point FFT results (Q31s) on ESP32C3:

| FFT Size | Accuracy 0 SQNR | Cycles | Accuracy 1 SQNR | Cycles |
|----------|-----------------|--------|-----------------|--------|
| 16       | 162.56          | 3810   | 167.63          | 3285   |
| 32       | 156.54          | 4479   | 168.58          | 5105   |
| 64       | 156.54          | 9673   | 168.58          | 11713  |
| 128      | 154.60          | 22045  | 168.58          | 26724  |
| 256      | 144.49          | 50608  | 162.56          | 61855  |
| 512      | 144.49          | 111303 | 156.54          | 137934 |
| 1024     | 142.56          | 245137 | 162.56          | 306313 |

Accuracy 0: MSB multiplication and Trucation
Accuracy 1: Q31 Multiplication using rounding 

Key observations:


- Theoretical and measured numerical accuracy match closely.

- Unscaled FFT (Q31) requires **1 additional bit per stage** to prevent overflow.

- Scaled FFT (Q31s) requires **approximately 0.5 additional bits per stage**.

- Comparison between scaled FFT (Q31s) and unscaled FFT (Q31) shows:
  - **25–30% higher numerical accuracy (SQNR)**
  - **3–7% better CPU performance**

- Overall, **Q31s provides a better accuracy-performance trade-off than Q31.**

### Accuracy vs Performance Trade-off

For Q31s:

- **Accuracy 0 → MSB/truncation based multiplication**
- **Accuracy 1 → rounding based multiplication**

Using rounding (Accuracy 1):

- improves SQNR by **~11–14%**
- increases execution cycles by **~24%**

- Assembly implementations achieve the expected performance targets.
 
## Build and Setup

 - Build and hardware performance measure steps are provided in doc/build.text

## Future Work

- Assembly optimization for INS, Auto-Sort and IN3 FFT variants.
- Combined stage optimization for Auto-Sort FFT.
- Further reduction of data movement and arithmetic complexity.