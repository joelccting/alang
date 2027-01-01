/** compile with -O3 -march=native
 * 若使用OpenMP再加 -fopenmp
 */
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
       const FX *ap = a_ptr + i * K;
       float best = -FLT_MAX;
       int j = 0;

       // 一次算 4 個 j，複用 ap[k]
       for (; j + 3 < row; j += 4) {
           const FX *bp0 = b_ptr + (j + 0) * K;
           const FX *bp1 = b_ptr + (j + 1) * K;
           const FX *bp2 = b_ptr + (j + 2) * K;
           const FX *bp3 = b_ptr + (j + 3) * K;

           __m256 s0a = _mm256_setzero_ps(), s0b = _mm256_setzero_ps();
           __m256 s1a = _mm256_setzero_ps(), s1b = _mm256_setzero_ps();
           __m256 s2a = _mm256_setzero_ps(), s2b = _mm256_setzero_ps();
           __m256 s3a = _mm256_setzero_ps(), s3b = _mm256_setzero_ps();

           int k = 0;
           for (; k + 1 < K; k += 2) {
               FX a0 = ap[k], a1 = ap[k + 1];
               s0a = _mm256_fmadd_ps(a0, bp0[k],     s0a);
               s0b = _mm256_fmadd_ps(a1, bp0[k + 1], s0b);

               s1a = _mm256_fmadd_ps(a0, bp1[k],     s1a);
               s1b = _mm256_fmadd_ps(a1, bp1[k + 1], s1b);

               s2a = _mm256_fmadd_ps(a0, bp2[k],     s2a);
               s2b = _mm256_fmadd_ps(a1, bp2[k + 1], s2b);

               s3a = _mm256_fmadd_ps(a0, bp3[k],     s3a);
               s3b = _mm256_fmadd_ps(a1, bp3[k + 1], s3b);
           }
           FX s0 = _mm256_add_ps(s0a, s0b);
           FX s1 = _mm256_add_ps(s1a, s1b);
           FX s2 = _mm256_add_ps(s2a, s2b);
           FX s3 = _mm256_add_ps(s3a, s3b);

           for (; k < K; ++k) {
               FX a0 = ap[k];
               s0 = _mm256_fmadd_ps(a0, bp0[k], s0);
               s1 = _mm256_fmadd_ps(a0, bp1[k], s1);
               s2 = _mm256_fmadd_ps(a0, bp2[k], s2);
               s3 = _mm256_fmadd_ps(a0, bp3[k], s3);
           }

           // 4 組 __m256 轉置後做水平加總（比逐一呼叫 4 次 hsum 少很多 shuffle）
           __m256 t0 = _mm256_unpacklo_ps(s0, s1);
           __m256 t1 = _mm256_unpackhi_ps(s0, s1);
           __m256 t2 = _mm256_unpacklo_ps(s2, s3);
           __m256 t3 = _mm256_unpackhi_ps(s2, s3);

           __m256 tt0 = _mm256_shuffle_ps(t0, t2, _MM_SHUFFLE(1, 0, 1, 0));
           __m256 tt1 = _mm256_shuffle_ps(t0, t2, _MM_SHUFFLE(3, 2, 3, 2));
           __m256 tt2 = _mm256_shuffle_ps(t1, t3, _MM_SHUFFLE(1, 0, 1, 0));
           __m256 tt3 = _mm256_shuffle_ps(t1, t3, _MM_SHUFFLE(3, 2, 3, 2));

           __m256 acc = _mm256_add_ps(_mm256_add_ps(tt0, tt1), _mm256_add_ps(tt2, tt3));
           __m128 sum4 = _mm_add_ps(_mm256_castps256_ps128(acc), _mm256_extractf128_ps(acc, 1));

           float tmp[4];
           _mm_storeu_ps(tmp, sum4);
           for (int lane = 0; lane < 4; ++lane) {
               if (tmp[lane] > best) best = tmp[lane];
           }
       }

       // 處理剩餘不足 4 的 j
       for (; j < row; ++j) {
           const FX *bp = b_ptr + j * K;
           FX sum = _mm256_setzero_ps();
           for (int k = 0; k < K; ++k) {
               sum = _mm256_fmadd_ps(ap[k], bp[k], sum);
           }
           __m128 hi = _mm256_extractf128_ps(sum, 1);
           __m128 lo = _mm256_castps256_ps128(sum);
           __m128 hilo = _mm_add_ps(hi, lo);
           __m128 xchg = _mm_movehl_ps(hilo, hilo);
           __m128 tmp = _mm_add_ps(xchg, hilo);
           __m128 tmp2 = _mm_shuffle_ps(tmp, tmp, 0x11);
           float res = _mm_cvtss_f32(_mm_add_ps(tmp, tmp2));
           if (res > best) best = res;
       }

       C[i] = best;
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
