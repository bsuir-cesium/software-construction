#include <stdio.h>
#define MAX_NAME_LENGTH 64
#define MAX_STUDENTS 50
#define SOURCE_FILE "DB.txt"
#define DESTINATION_FILE "excellent.txt"

typedef struct {
    char surname[MAX_NAME_LENGTH];
    int grade;
} Student;

int main(void) {
    static Student students[MAX_STUDENTS];
    int student_count = 0;

    FILE *db_read = fopen(SOURCE_FILE, "r");
    if (db_read == NULL) {
        perror("Не удалось открыть исходный файл");
        return 1;
    }

    while (!feof(db_read) && student_count < MAX_STUDENTS) {
        if (fscanf(db_read, "%63s %d", students[student_count].surname, &students[student_count].grade) == 2) {
            student_count++;
        } else {
            if (ferror(db_read)) {
                perror("Ошибка чтения файла");
                fclose(db_read);
                return 1;
            }
            break;
        }
    }

    if (!feof(db_read) && student_count == MAX_STUDENTS) {
        fprintf(stderr, "Превышено максимальное количество студентов (%d)\n", MAX_STUDENTS);
        char tmp_surname[MAX_NAME_LENGTH];
        int tmp_grade;
        while (fscanf(db_read, "%63s %d", tmp_surname, &tmp_grade) == 2) {
        }
    }

    fclose(db_read);

    FILE *excellent_write = fopen(DESTINATION_FILE, "w");
    if (excellent_write == NULL) {
        perror("Не удалось открыть файл для отличников");
        return 1;
    }

    FILE *db_write = fopen(SOURCE_FILE, "w");
    if (db_write == NULL) {
        perror("Не удалось открыть исходный файл для записи");
        fclose(excellent_write);
        return 1;
    }

    for (int i = 0; i < student_count; ++i) {
        if (students[i].grade > 8) {
            fprintf(excellent_write, "%s %d\n", students[i].surname, students[i].grade);
        } else {
            fprintf(db_write, "%s %d\n", students[i].surname, students[i].grade);
        }
    }

    fclose(excellent_write);
    fclose(db_write);

    printf("Обработка завершена. Обработано записей: %d\n", student_count);
    return 0;
}