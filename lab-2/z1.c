#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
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

int main() {
    char base[MAX_WORDS][MAX_WORD_LEN];
    char input_words[MAX_WORDS][MAX_WORD_LEN];
    char buffer[10000];
    
    int base_count = 0;
    int input_count = 0;
    
    printf("Введите базу шифра: ");
    read_line(buffer, sizeof(buffer));
    base_count = split_words(buffer, base);
    
    printf("Введите шифруемое предложение: ");
    read_line(buffer, sizeof(buffer));
    input_count = split_words(buffer, input_words);
    

    int base_idx = 0;
    int input_idx = 0;
    int first_output = 1;
    
    while (input_idx < input_count) {
        if (base_idx < base_count) {
            if (!first_output) printf("_");
            printf("%s", base[base_idx++]);
            first_output = 0;
        }
        
        if (base_idx < base_count) {
            printf("_%s", base[base_idx++]);
        }
        
        if (input_idx < input_count) {
            printf("_%s", input_words[input_idx++]);
        }
    }
    
    while (base_idx < base_count) {
        printf("_%s", base[base_idx++]);
    }
    
    printf("\n");
    
    return 0;
}
