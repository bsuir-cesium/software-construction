#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int value;
    struct Node *left;
    struct Node *right;
} Node;

Node *create_node(int value) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (node == NULL) {
        printf("Ошибка: не удалось выделить память для узла.\n");
        exit(EXIT_FAILURE);
    }
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}
void free_tree(Node *node) {
    if (node == NULL) {
        return;
    }
    free_tree(node->left);
    free_tree(node->right);
    free(node);
}

int count_single_child_nodes(Node *node) {
    if (node == NULL) {
        return 0;
    }

    int count = 0;
    int has_left = node->left != NULL;
    int has_right = node->right != NULL;

    if ((has_left && !has_right) || (!has_left && has_right)) {
        count = 1;
    }

    return count + count_single_child_nodes(node->left) + count_single_child_nodes(node->right);
}

static void print_tree_internal(Node *node, const char *prefix, int is_left, int is_root) {
    if (node == NULL) {
        return;
    }

    if (is_root) {
        printf("%d\n", node->value);
    } else {
        printf("%s", prefix);
        printf("%s%d\n", is_left ? "├── " : "└── ", node->value);
    }

    char next_prefix[256];
    if (is_root) {
        /* для дочерних узлов корня отступ не нужен */
        next_prefix[0] = '\0';
    } else {
        snprintf(next_prefix, sizeof(next_prefix), "%s%s", prefix, is_left ? "│   " : "    ");
    }

    if (node->left != NULL || node->right != NULL) {
        if (node->left != NULL && node->right != NULL) {
            print_tree_internal(node->left, next_prefix, 1, 0);
            print_tree_internal(node->right, next_prefix, 0, 0);
        } else if (node->left != NULL) {
            print_tree_internal(node->left, next_prefix, 0, 0);
        } else {
            print_tree_internal(node->right, next_prefix, 0, 0);
        }
    }
}

void print_tree(Node *node, const char *prefix, int is_left) {
    (void)prefix;
    (void)is_left;

    if (node == NULL) {
        printf("(пустое дерево)\n");
        return;
    }

    print_tree_internal(node, "", 0, 1);
}

void print_current_node(Node *current) {
    if (current == NULL) {
        printf("Текущий узел: NULL\n");
    } else {
        printf("Текущий узел: значение = %d\n", current->value);
        printf("  Левый сын: %s\n", current->left ? "существует" : "отсутствует");
        printf("  Правый сын: %s\n", current->right ? "существует" : "отсутствует");
    }
}

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void add_left_child(Node *current) {
    if (current == NULL) {
        printf("Нет текущего узла.\n");
        return;
    }
    if (current->left != NULL) {
        printf("Левый сын уже существует.\n");
        return;
    }
    int value;
    printf("Введите значение для левого сына: ");
    if (scanf("%d", &value) != 1) {
        printf("Ошибка ввода.\n");
        clear_input_buffer();
        return;
    }
    current->left = create_node(value);
}

void add_right_child(Node *current) {
    if (current == NULL) {
        printf("Нет текущего узла.\n");
        return;
    }
    if (current->right != NULL) {
        printf("Правый сын уже существует.\n");
        return;
    }
    int value;
    printf("Введите значение для правого сына: ");
    if (scanf("%d", &value) != 1) {
        printf("Ошибка ввода.\n");
        clear_input_buffer();
        return;
    }
    current->right = create_node(value);
}

void print_menu(void) {
    printf("\nМеню:\n");
    printf("1. Показать текущий узел\n");
    printf("2. Перейти к левому сыну\n");
    printf("3. Перейти к правому сыну\n");
    printf("4. Перейти к корню\n");
    printf("5. Добавить левого сына\n");
    printf("6. Добавить правого сына\n");
    printf("7. Вывести всё дерево\n");
    printf("8. Посчитать узлы с одной связью\n");
    printf("9. Выход\n");
    printf("Ваш выбор: ");
}

int main(void) {
    int root_value;
    printf("Введите значение корневого узла: ");
    if (scanf("%d", &root_value) != 1) {
        printf("Ошибка ввода. Завершение программы.\n");
        return 1;
    }

    Node *root = create_node(root_value);
    Node *current = root;

    int choice;
    for (;;) {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода.\n");
            clear_input_buffer();
            continue;
        }

        switch (choice) {
            case 1:
                print_current_node(current);
                break;
            case 2:
                if (current != NULL && current->left != NULL) {
                    current = current->left;
                } else {
                    printf("Левого сына нет.\n");
                }
                break;
            case 3:
                if (current != NULL && current->right != NULL) {
                    current = current->right;
                } else {
                    printf("Правого сына нет.\n");
                }
                break;
            case 4:
                current = root;
                break;
            case 5:
                add_left_child(current);
                break;
            case 6:
                add_right_child(current);
                break;
            case 7:
                if (root == NULL) {
                    printf("(пустое дерево)\n");
                } else {
                    print_tree(root, "", 0);
                }
                break;
            case 8: {
                int count = count_single_child_nodes(root);
                printf("Количество узлов с одной связью: %d\n", count);
                break;
            }
            case 9:
                free_tree(root);
                return 0;
            default:
                printf("Неизвестный пункт меню.\n");
                break;
        }
    }
}

