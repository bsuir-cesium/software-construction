#include <stdio.h>

int main() 
{
    int n;
    scanf("%d", &n);

    int arr[n];
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    if (n <= 2) {
        printf("YES\n");
        return 0;
    }

    int p1 = 1, p2 = 1;
    for (int i = 0; i < n - 1; i++) {
        if (i % 2 == 0) {
            if (arr[i] >= arr[i + 1]) p1 = 0;
            if (arr[i] <= arr[i + 1]) p2 = 0;
        } else {
            if (arr[i] <= arr[i + 1]) p1 = 0;
            if (arr[i] >= arr[i + 1]) p2 = 0;
        }
    }

    if (p1 || p2) printf("YES\n");
    else printf("NO\n");

    return 0;
}