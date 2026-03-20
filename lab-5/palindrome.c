#include <stdio.h>
#include <stdbool.h>

#define MAX_SIZE 1000

typedef struct Stack {
    char data[MAX_SIZE];
    int top;
} Stack;

void initStack(Stack *s) {
    s->top = -1;
}

bool isEmpty(Stack *s) {
    return s->top == -1;
}

void push(Stack *s, char value) {
    if (s->top >= MAX_SIZE - 1) {
        return;
    }
    s->data[++s->top] = value;
}

char pop(Stack *s) {
    if (isEmpty(s)) {
        return '\0';
    }
    return s->data[s->top--];
}

int getSize(Stack *s) {
    return s->top + 1;
}

void readText(Stack *s) {
    char ch;
    printf("Введите текст (оканчивается точкой): ");
    
    while ((ch = getchar()) != '.') {
        if (ch != '\n' && ch != ' ') {
            push(s, ch);
        }
    }
}

bool isSymmetric(Stack *s1, Stack *s2) {
    while (!isEmpty(s1) && !isEmpty(s2)) {
        if (pop(s1) != pop(s2)) {
            return false;
        }
    }
    return isEmpty(s1) && isEmpty(s2);
}

int main() {
    Stack stack1, stack2;
    initStack(&stack1);
    initStack(&stack2);
    
    readText(&stack1);
    
    int size = getSize(&stack1);
    
    if (size == 0) {
        printf("Текст пуст\n");
        return 0;
    }
    
    int halfSize = size / 2;
    
    for (int i = 0; i < halfSize; i++) {
        push(&stack2, pop(&stack1));
    }
    
    if (size % 2 == 1) {
        pop(&stack1);
    }
    
    if (isSymmetric(&stack1, &stack2)) {
        printf("Текст является палиндромом\n");
    } else {
        printf("Текст не является палиндромом\n");
    }
    
    return 0;
}
