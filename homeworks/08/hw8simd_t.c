#include <mmintrin.h>
#include <xmmintrin.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
   float A[100] __attribute__ ((aligned(16)));
   float B[100] __attribute__ ((aligned(16)));
   float C[100] __attribute__ ((aligned(16)));

   __m128 *a_ptr, *b_ptr, *c_ptr;
   int i;

   // assign a random value to each elements in A and B.
   for (i=0; i<100; i++) {
      A[i] = (float) rand();
      B[i] = (float) rand();
   }

   // make a_ptr,b_ptr,c_ptr points to A,B,C.
   a_ptr = (__m128*) A;
   b_ptr = (__m128*) B;
   c_ptr = (__m128*) C;

   // do SIMD add oepration.
   for (i=0; i<100/4; i++)
      c_ptr[i] = _mm_add_ps(a_ptr[i], b_ptr[i]); 

   // print out the results.
   for (i=0; i<100; i++)
      printf("%f + %f = %f\n", A[i], B[i], C[i]);

   return 0;
} 
