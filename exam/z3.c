#include <stdio.h>

int main(void) {
    int N, K;
    scanf("%d %d", &N, &K);
    
    int arr[N];
    for (int i = 0; i < N; i++)
        scanf("%d", &arr[i]);
    
    for (int i = K - 1; i < N - 1; i++)
        arr[i] = arr[i + 1];
    
    for (int i = 0; i < N - 1; i++)
        printf("%7d", arr[i]);
    printf("\n");
    
    return 0;
}
