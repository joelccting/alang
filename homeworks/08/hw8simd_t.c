#include <immintrin.h>
#include <mmintrin.h>
#include <xmmintrin.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define row 100 
#define col 1000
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

   FX *a_ptr, *b_ptr, *c_ptr;
   int i, j, idx;

   // ====== Read input data.
   // open data.txt
   FILE *file = fopen("data.txt", "r");
   if (file == NULL) {
      perror("Cant open file");
      return 1;
   }

   // Read vector A
   for (i = 0; i < row; i++) {
      for (j = 0; j < col; j++) {
          if (1 != fscanf(file, "%f", &A[i * row + j])) {
              perror("Fail fscanf");
              return 1;
          }
      }
   }

   // Read vector B
   for (i = 0; i < row; i++) {
      for (j = 0; j < col; j++) {
          if (1 != fscanf(file, "%f", &B[i * row + j])) {
              perror("Fail fscanf");
              return 1;
          } 
      }
   }

   fclose(file);
   // ====== End of Read input data.
 
   // make a_ptr,b_ptr,c_ptr points to A,B,C.
   a_ptr = (FX *) A;
   b_ptr = (FX *) B;
   c_ptr = (FX *) C;

   struct timespec time1, time2;
   clock_gettime(CLOCK_MONOTONIC, &time1);
   
   // ====== Computation
   // do SIMD add operation.

   for (i = 0; i < row; ++i) {
       for (j = 0; j < col / 8; j++) {
           idx = i * row + j;
           c_ptr[idx] = _mm256_mul_ps(a_ptr[idx], b_ptr[idx]);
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
       fprintf(file, "%f", R[i][col - 1]);

       if (i != row - 1) {
          fprintf(file, "\n");
       }
    }

    fclose(file);

   return 0;
} 
