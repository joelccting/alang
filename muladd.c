#include <stdio.h>

int MulAdd(int m, int n, int s)
{
    int r = 0;
    asm volatile ( "MOV r1, %[mm], LSL #1 \n\t"
            "ADD r1, r1, %[nn], LSL #2 \n\t"
            "ADD r1, r1, %[ss], LSL #3 \n\t"
            "MOV %[rr], r1 \n\t"
            :[rr] "=r" (r)
            :[mm] "r" (m), [nn] "r" (n), [ss] "r" (s)
            :"r1"
            );
    return r;
}

int main(void)
{
    int result = MulAdd(12, 4, 10);
    printf("%d\n");
    return 0;
}
