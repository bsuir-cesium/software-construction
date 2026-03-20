#include <stdio.h>

int main()
{
    int A, D, count = 0, digits[32];

    scanf("%d %d", &A, &D);

    if (A == 0) {
        printf("0\n");
        return 0;
    }

    while (A > 0) {
        digits[count++] = A % D;
        A /= D;
    }
    for (int i = count - 1; i >= 0; i--)
    {
        printf("%d", digits[i]);
    }
    printf("\n");
    
    return 0;
}