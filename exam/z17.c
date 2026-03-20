#include <stdio.h>

int main()
{
    char S[256];
    char res[256];
    fgets(S, 256, stdin);

    char C;
    scanf("%c", &C);

    int i = 0, j = 0;
    while (S[i] != '\0') {
        if (S[i] != C) {
            res[j] = S[i];
            j++;
        }
        i++;
    }
    res[j] = '\0';
    printf("%s", res);
    return 0;
}