#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <float.h>
#include <string.h>

//#define DEBUG (1)
#if defined(DEBUG)
#define row 4 
#define col 4 
#else
#define row 100 
#define col 1000
#endif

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
    int i, j, k;
    float A[row][col], B[row][col], R[row][col];

    // ====== Read input data.
#if defined(DEBUG)
    FILE *file = fopen("sample.txt", "r");
#else
    // open data.txt
    FILE *file = fopen("data.txt", "r");
#endif
    if (file == NULL) {
       perror("Cant open file");
       return 1;
    }

    // Read vector A
    for (i = 0; i < row; i++) {
       for (j = 0; j < col; j++) {
           if (1 != fscanf(file, "%f", &A[i][j])) {
               perror("Fail fscanf");
               return 1;
           }
       }
    }

    // Read vector B
    for (i = 0; i < row; i++) {
       for (j = 0; j < col; j++) {
           if (1 != fscanf(file, "%f", &B[i][j])) {
               perror("Fail fscanf");
               return 1;
           } 
       }
    }

    fclose(file);
    // ====== End of Read input data.

    // reset R[][]
    for (i = 0; i < row; ++i)
        for (j = 0; j < row; ++j)
            R[i][j] = FLT_MIN;

    struct timespec time1, time2;
    clock_gettime(CLOCK_MONOTONIC, &time1);

    // ====== Computation
    // Do your computation HERE.

    for (i = 0; i < row; i++) {
        for (j = 0; j < row; j++) {
            for (k = 0; k < col; k++) {
                R[i][j] += A[i][k] * B[j][k];
            }
        }
    }
    
    for (i = 0; i < row; i++) {
        for (j = 0; j < row; j++){
            if (R[i][col - 1] < R[i][j]) 
                R[i][col - 1] = R[i][j]; 
        }
    }
    // ====== End of Computation

    clock_gettime(CLOCK_MONOTONIC, &time2);

    // print computation time
    printf("%ld:%09ld\n", diff(time1, time2).tv_sec, diff(time1, time2).tv_nsec);



    // ====== Output data.
    // open output.txt
    file = fopen("output.txt", "w");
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
