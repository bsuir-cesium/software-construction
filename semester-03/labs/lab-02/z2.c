#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 100

int split_words(char *str, char words[][MAX_WORD_LEN]) {
    int count = 0;
    int i = 0;
    int word_start = -1;
    
    while (str[i] != '\0') {
        if (str[i] != '_') {
            if (word_start == -1) {
                word_start = i;
            }
        } else {
            if (word_start != -1) {
                int len = i - word_start;
                if (len > 0 && len < MAX_WORD_LEN) {
                    strncpy(words[count], str + word_start, len);
                    words[count][len] = '\0';
                    count++;
                }
                word_start = -1;
            }
        }
        i++;
    }
    
    if (word_start != -1) {
        int len = i - word_start;
        if (len > 0 && len < MAX_WORD_LEN) {
            strncpy(words[count], str + word_start, len);
            words[count][len] = '\0';
            count++;
        }
    }
    
    return count;
}

void read_line(char *buffer, int size) {
    int i = 0;
    int c;
    while (i < size - 1 && (c = getchar()) != '\n' && c != EOF) {
        buffer[i++] = c;
    }
    buffer[i] = '\0';
}

void swap_words(char words[][MAX_WORD_LEN], int i, int j) {
    if (i == j) return;
    char temp[MAX_WORD_LEN];
    strncpy(temp, words[i], MAX_WORD_LEN);
    temp[MAX_WORD_LEN - 1] = '\0';
    strncpy(words[i], words[j], MAX_WORD_LEN);
    words[i][MAX_WORD_LEN - 1] = '\0';
    strncpy(words[j], temp, MAX_WORD_LEN);
    words[j][MAX_WORD_LEN - 1] = '\0';
}

void print_permutation(char words[][MAX_WORD_LEN], int n) {
    for (int i = 0; i < n; i++) {
        if (i > 0) printf("_");
        printf("%s", words[i]);
    }
    printf("\n");
}

void generate_permutations(char words[][MAX_WORD_LEN], int start, int n) {
    if (start >= n) {
        print_permutation(words, n);
        return;
    }
    
    for (int i = start; i < n; i++) {
        swap_words(words, start, i);
        generate_permutations(words, start + 1, n);
        swap_words(words, start, i);
    }
}

int main() {
    char words[MAX_WORDS][MAX_WORD_LEN];
    char buffer[10000];
    
    printf("Введите предложение: ");
    read_line(buffer, sizeof(buffer));
    
    int word_count = split_words(buffer, words);
    
    if (word_count == 0) {
        printf("Нет слов для перестановки.\n");
        return 0;
    }
    
    printf("Перестановки:\n");
    generate_permutations(words, 0, word_count);
    
    return 0;
}
