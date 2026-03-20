#include <stdio.h>

int main()
{
    char str[256], result[256];
    fgets(str, 256, stdin);

    int i = 0, j = 0, first = 1, neg = 0;
    while (str[i] != '\0') {
        while (str[i] == ' ') i++;
        if (str[i] == '\0' || str[i] =='\n') break;
        if (str[i] >= '0' && str[i] <= '9') {
            if (!first) result[j++] = ',';
            first = 0;
            while (str[i] >= '0' && str[i] <= '9') {
                result[j++] = str[i++];
            }
        } else {
            while (str[i] != ' ' && str[i] != '\0' && str[i] != '\n') i++;
        }
    }
    result[j] = '\0';
    printf("%s\n", result);

    return 0;
}