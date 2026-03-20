#include <stdio.h>

int main()
{
    char str[256];
    fgets(str, 256, stdin);
    char C;
    scanf("%c", &C);
    int i = 0, count = 0;
    while (str[i] != '\0') {
        if (str[i] == C || str[i] == C + ('a' - 'A')) count++;
        i++;
    }
    printf("%f", (float)count / ((float)i - 1));
    return 0;
}