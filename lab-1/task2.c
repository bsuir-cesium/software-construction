#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 5

void printMatrix(int matrix[ARRAY_SIZE][ARRAY_SIZE], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%2d ", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}


int main() {
    int array[ARRAY_SIZE][ARRAY_SIZE];
    srand(time(NULL));

    for (int i = 0; i < ARRAY_SIZE; i++) {
        for (int j = 0; j < ARRAY_SIZE; j++) {
            array[i][j] = rand() % 100;
        }
    }
    printf("Original matrix:\n");
    printMatrix(array, ARRAY_SIZE);

    for (int j = 0; j < ARRAY_SIZE; j++) {
        int min = 0;
        for (int i = 1; i < ARRAY_SIZE; i++) {
            if (array[i][j] < array[min][j]) {
                min = i;
            }
        }
        if (min != ARRAY_SIZE - j - 1) {
            array[min][j] ^= array[ARRAY_SIZE - j - 1][j];
            array[ARRAY_SIZE - j - 1][j] ^= array[min][j];
            array[min][j] ^= array[ARRAY_SIZE - j - 1][j];
        }
        
    }

    printf("Modified matrix:\n");
    printMatrix(array, ARRAY_SIZE);

    return 0;
}