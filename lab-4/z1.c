#include <stdio.h>

int main() {
    FILE *fA = fopen("A.txt", "r");
    FILE *fB = fopen("B.txt", "w");
    FILE *fC = fopen("C.txt", "w");

    if (fA == NULL || fB == NULL || fC == NULL) {
        perror("Error opening file\n");
        return 1;
    }

    int ch;
    int number = 0;
    int sign = 1;
    int reading = 0;

    while ((ch = fgetc(fA)) != EOF) {
        if (ch >= '0' && ch <= '9') {
            reading = 1;
            number = number * 10 + (ch - '0');
        } else if (ch == '-') {
            sign = -1;
        } else if (reading) {
            if (sign == -1) number = -number;
            if (number % 2 == 0) {
                fprintf(fB, "%d ", number);
            } else {
                fprintf(fC, "%d ", number);
            }
            number = 0;
            reading = 0;
            sign = 1;
        }
    }
    if (reading == 1) {
        if (sign == -1) number = -number;
        if (number % 2 == 0) {
            fprintf(fB, "%d ", number);
        } else {
            fprintf(fC, "%d ", number);
        }
    }

    fclose(fA);
    fclose(fB);
    fclose(fC);
}