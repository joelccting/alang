#include <stdio.h>
#include <stdlib.h>

void maxPool2x2(int [][5], int, int, int []);

int main(void)
{
    int input_matrix[5][5] = {
        {1, 2, 3, 4, 5},
        {6, 7, 8, 9, 0},
        {3, 2, 1, 4, 2},
        {1, 2, 0, 4, 5},
        {9, 2, 8, 4, 1}
    };
    int number_of_rows = 5,
        number_of_columns = 5;
    int *result_matrix = NULL;

    result_matrix = (int *)malloc(sizeof(int) * 9);
    if (!result_matrix) {
        printf("Fail to malloc\n");
        return 0;
    }
    
    maxPool2x2(input_matrix,
            number_of_rows,
            number_of_columns,
            result_matrix);

    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j) {
            printf("%d ", result_matrix[i * 3 + j]);
        }

        printf("\n");
    }


    return 0;
}
