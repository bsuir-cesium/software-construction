#include <stdio.h>

int main()
{
    int M, N;
    scanf("%d %d", &M, &N);

    int arr[M][N];

    for (int i = 0; i < M; i++)
    {
        printf("Row #%d:\n", i + 1);
        for (int j = 0; j < N; j++)
        {
            scanf("%d", &arr[i][j]);
        }
    }

    int res = 0, col = 0, temp;
    
    for (int j = 0; j < N; j++)
    {
        temp = 0;
        for (int i = 0; i < M; i++)
        {
            temp += arr[i][j];
        }
        if (temp > res) {
            col = j;
            res = temp;
        }
    }

    printf("Column %d, Sum %d\n", col, res);

    return 0;
}