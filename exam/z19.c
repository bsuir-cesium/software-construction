#include <stdio.h>
#include <stdlib.h>

int main()
{
    char *str = malloc(256);
    if (str == NULL) return 1;
    fgets(str, 256, stdin);

    char c;
    scanf("%c", &c);

    int i = 0, isWord = 0, isSym = 0, count = 0;
    while (str[i] != '\0') {
        if (str[i] == ' ') {
            isWord = 0;
            if (isSym) count++;
            isSym = 0;
        } else {
            isWord = 1;
            if (str[i] == c) isSym = 1;
        }
        i++;
    }

    printf("%d\n", count);
    free(str);

    return 0;
}