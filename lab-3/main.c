#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 20
#define MAX_GROUP_LEN 10
#define MAX_STUDENTS 20

typedef struct {
    char surname[MAX_NAME_LEN];
    char group[MAX_GROUP_LEN];
    int in_dormitory;
} Student;

void print_menu(void) {
    printf("\n=== MENU ===\n");
    printf("1. Add a new student\n");
    printf("2. View all students\n");
    printf("3. Show students living in dormitory (sorted by surname)\n");
    printf("4. Exit\n");
    printf("Enter a choice: ");
}

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void add_student(Student* students, int* count) {
    if (*count >= MAX_STUDENTS) {
        printf("Maximum number of students reached!\n");
        return;
    }
    
    printf("\nEnter surname: ");
    scanf("%s", students[*count].surname);
    
    printf("Enter group: ");
    scanf("%s", students[*count].group);
    
    printf("Living in dormitory? (1 - yes, 0 - no): ");
    scanf("%d", &students[*count].in_dormitory);
    
    (*count)++;
    printf("Student added successfully!\n");
}

void print_all_students(Student* students, int count) {
    if (count == 0) {
        printf("\nNo students in the list.\n");
        return;
    }
    
    printf("\n=== ALL STUDENTS ===\n");
    for (int i = 0; i < count; i++) {
        printf("%d. Surname: %s, Group: %s, Dormitory: %s\n", 
               i + 1,
               students[i].surname,
               students[i].group,
               students[i].in_dormitory ? "Yes" : "No");
    }
}

int compare_surnames(const void* a, const void* b) {
    const Student* student_a = (const Student*)a;
    const Student* student_b = (const Student*)b;
    return strcmp(student_a->surname, student_b->surname);
}

void show_dormitory_students_sorted(Student* students, int count) {
    Student dormitory_students[MAX_STUDENTS];
    int dormitory_count = 0;
    
    for (int i = 0; i < count; i++) {
        if (students[i].in_dormitory) {
            dormitory_students[dormitory_count] = students[i];
            dormitory_count++;
        }
    }
    
    if (dormitory_count == 0) {
        printf("\nNo students living in dormitory found.\n");
        return;
    }
    
    qsort(dormitory_students, dormitory_count, sizeof(Student), compare_surnames);
    
    printf("\n=== STUDENTS LIVING IN DORMITORY (SORTED BY SURNAME) ===\n");
    for (int i = 0; i < dormitory_count; i++) {
        printf("%d. Surname: %s, Group: %s\n", 
               i + 1,
               dormitory_students[i].surname,
               dormitory_students[i].group);
    }
    
    printf("\nTotal number of students living in dormitory: %d\n", dormitory_count);
}

int main(void) {
    Student students[MAX_STUDENTS];
    int student_count = 0;
    int choice;
    
    printf("=== STUDENT MANAGEMENT SYSTEM ===\n");
    
    while (1) {
        print_menu();
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clear_input_buffer();
            continue;
        }
        
        switch (choice) {
            case 1:
                add_student(students, &student_count);
                clear_input_buffer();
                break;
            case 2:
                print_all_students(students, student_count);
                break;
            case 3:
                show_dormitory_students_sorted(students, student_count);
                break;
            case 4:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice. Please select 1-4.\n");
        }
    }
    
    return 0;
}
