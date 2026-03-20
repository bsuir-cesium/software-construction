#include <stdio.h>
#include <limits.h>

int main()
{
    int m, n;
    scanf("%d %d", &m, &n);
    int arr[m][n];

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &arr[i][j]);
        }
    }

    int temp, res = INT_MAX, index;
    for (int i = 0; i < m; i++)
    {
        temp = 0;
        for (int j = 0; j < n; j++)
        {
            temp += arr[i][j];
        }
        if (temp < res) {
            index = i;
            res = temp;
        }
    }

    printf("Result: %d\n", index);

    return 0;
}