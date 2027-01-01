#include <immintrin.h>
#include <mmintrin.h>
#include <xmmintrin.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <float.h>

//#define DEBUG (1)
#if defined(DEBUG)
#define row 4 
#define col 8
#else
#define row 100 
#define col 1000
#endif
#define ALIGN 32
typedef __m256 FX;

struct timespec diff(struct timespec start, struct timespec end) {
    struct timespec temp;

    if ((end.tv_nsec-start.tv_nsec) < 0) {
       temp.tv_sec = end.tv_sec-start.tv_sec - 1;
       temp.tv_nsec = 1000000000 + end.tv_nsec-start.tv_nsec;
    } else { 
       temp.tv_sec = end.tv_sec-start.tv_sec;
       temp.tv_nsec = end.tv_nsec-start.tv_nsec;
    }

    return temp;
}

int main(void)
{
   float A[row * col] __attribute__ ((aligned(ALIGN)));
   float B[row * col] __attribute__ ((aligned(ALIGN)));
   float C[row * col] __attribute__ ((aligned(ALIGN)));

   FX *a_ptr, *b_ptr;//, *c_ptr;
   int i, j, k, iidx, jidx;

   // ====== Read input data.
   // open data.txt
#if defined(DEBUG)
   FILE *file = fopen("sample_simd.txt", "r");
#else
   FILE *file = fopen("data.txt", "r");
#endif
   if (file == NULL) {
      perror("Cant open file");
      return 1;
   }

   // Read vector A
   for (i = 0; i < row; i++) {
      for (j = 0; j < col; j++) {
          if (1 != fscanf(file, "%f", &A[i * col + j])) {
              perror("Fail fscanf A");
              return 1;
          }
      }
   }

   // Read vector B
   for (i = 0; i < row; i++) {
      for (j = 0; j < col; j++) {
          if (1 != fscanf(file, "%f", &B[i * col + j])) {
              perror("Fail fscanf B");
              return 1;
          } 
      }
   }

   fclose(file);
   // ====== End of Read input data.
 
   // make a_ptr,b_ptr,c_ptr points to A,B,C.
   a_ptr = (FX *) A;
   b_ptr = (FX *) B;
   //c_ptr = (FX *) C;

   struct timespec time1, time2;
   clock_gettime(CLOCK_MONOTONIC, &time1);
  
   const int K = col / 8;
   // ====== Computation
   // do SIMD add operation.

   for (i = 0; i < row; ++i) {
       C[i] = -FLT_MAX;
       for (j = 0; j < row; j++) {
            
           FX sum = _mm256_setzero_ps();
           for (k = 0; k < K; k++) {
               iidx = i * K + k;
               jidx = j * K + k;
               sum = _mm256_add_ps(sum,  _mm256_mul_ps(a_ptr[iidx], b_ptr[jidx]));
           }

            __m128 hi = _mm256_extractf128_ps(sum, 1); //sum[255:128]
            __m128 lo = _mm256_castps256_ps128(sum); //sum[127:0]
            __m128 hilo = _mm_add_ps(hi, lo);

            __m128 xchg = _mm_movehl_ps(hilo, hilo);
            __m128 tmp = _mm_add_ps(xchg, hilo);
            __m128 tmp2 = _mm_shuffle_ps(tmp, tmp, 0x11);
            tmp = _mm_add_ps(tmp, tmp2);
            float res = _mm_cvtss_f32(tmp);
            if (res > C[i])
                C[i] = res;
       } 
   }

   // ====== End of Computation

   clock_gettime(CLOCK_MONOTONIC, &time2);

    // print computation time
    printf("%ld:%09ld\n", diff(time1, time2).tv_sec, diff(time1, time2).tv_nsec);

   // print out the results.
//   for (i=0; i<100; i++)
//      printf("%f + %f = %f\n", A[i], B[i], C[i]);

    // ====== Output data.
    // open output.txt
    file = fopen("output_simd.txt", "w");
    if (file == NULL) {
        perror("Cant open file");
        return 1;
    }

    // write the results to output.txt
    for (i = 0; i < row; i++) {
       fprintf(file, "%f", C[i]);

       if (i != row - 1) {
          fprintf(file, "\n");
       }
    }

    fclose(file);

   return 0;
} 
