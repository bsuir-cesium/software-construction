#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 6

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

    for (int i = 0; i < ARRAY_SIZE; i++) {
        int min = 0;
        int max = 0;
        for (int j = 1; j < ARRAY_SIZE; j++) {
            if (array[i][j] > array[i][max]) {
                max = j;
            } else if (array[i][j] < array[i][min]) {
                min = j;
            }
        }
        if (min != max) {
            array[i][min] ^= array[i][max];
            array[i][max] ^= array[i][min];
            array[i][min] ^= array[i][max];
        }        
    }

    printf("Modified matrix:\n");
    printMatrix(array, ARRAY_SIZE);

    return 0;
}