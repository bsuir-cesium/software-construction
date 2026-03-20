#include <stdio.h>
#include <limits.h>

int main()
{
    int N;
    scanf("%d", &N);

    int arr[N];
    for (int i = 0; i < N; i++) {
        scanf("%d", &arr[i]);
    }

    int found = 0, res = INT_MAX;
    for (int i = 0; i < N; i++) {
        if (arr[i] % 2 == 0 && arr[i] < res) {
            res = arr[i];
            found = 1;
        }
    }

    if (found) printf("%d\n", res);
    else printf("no\n");

    return 0;
}