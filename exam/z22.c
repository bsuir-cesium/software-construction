#include <stdio.h>

int main()
{
    char input[256];
    fgets(input, 256, stdin);

    int count = 0, i = 0;
    while (input[i] != NULL)
    {
        if (input[i] >= 'A' && input[i] <= 'Z') count++;
        i++;
    }

    printf("Ans: %d", count);

    return 0;
}