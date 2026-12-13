#include "stdio.h"

int main()
{
    int input;
    scanf("%d", &input);
    if (input > 0 && ((input&(input-1)) == 0)) printf("Yes\n");
    else printf("no\n");
    return 0;
}