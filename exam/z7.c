#include <stdio.h>
#include <stdlib.h>

int main()
{
    unsigned int len, k, j = 0;
    scanf("%u", &len);

    int *arr = malloc(len * sizeof(int));
    if (arr == NULL) return 1;

    for (unsigned int i = 0; i < len; i++) {
        scanf("%d", &arr[i]);
    }

    scanf("%u", &k);

    if (k < 1 || k > len) {
        free(arr);
        return 1;
    }

    for (unsigned int i = 0; i < len; i++) {
        if (i + 1 != k) arr[j++] = arr[i];
    }

    for (unsigned int i = 0; i < len - 1; i++) {
        printf("%d ", arr[i]);
    }
    free(arr);

    return 0;
}