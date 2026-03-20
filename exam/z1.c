#include <stdio.h>

int main() {
    char str[200];
    int M, count = 0;
    
    printf("Введите строку: ");
    fgets(str, 200, stdin);
    
    printf("Введите число M: ");
    scanf("%d", &M);
    
    int i = 0;
    while (str[i] != '\0') {
        while (str[i] == ' ') i++;
        
        if (str[i] >= '0' && str[i] <= '9') {
            int num = 0;
            while (str[i] >= '0' && str[i] <= '9') {
                num = num * 10 + (str[i] - '0');
                i++;
            }
            
            if (num == M) count++;
        } else {
            while (str[i] != ' ' && str[i] != '\0') i++;
        }
    }
    
    printf("Количество вхождений %d: %d\n", M, count);
    
    return 0;
}
