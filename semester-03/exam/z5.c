#include <stdio.h>

int main()
{
    int N = 1;
    scanf("%d", &N);

    for (int i = 1; i <= N; i++) {
        printf("2^%d - %d\n", i, 1 << i);
    }

    return 0;
}