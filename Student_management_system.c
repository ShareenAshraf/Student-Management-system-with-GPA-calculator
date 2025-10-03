#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    char name[100];
    int subjects;
    float *marks;
    float gpa10;
    float gpa4;
};

// Function declarations
void addStudent();
void viewStudents();
float calculateGPA(int subjects, float marks[]);
float convertToGPA4(float gpa10);

int main() {
    int choice;

    while (1) {
        printf("\n===== Student Management System =====\n");
        printf("1. Add Student Record\n");
        printf("2. View Student Records\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                viewStudents();
                break;
            case 3:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

void addStudent() {
    FILE *fp = fopen("students.dat", "ab");
    if (!fp) {
        printf("Error opening file.\n");
        return;
    }

    struct Student student;
    printf("\nEnter Student Name: ");
    getchar(); // consume newline
    fgets(student.name, sizeof(student.name), stdin);
    student.name[strcspn(student.name, "\n")] = '\0'; // remove newline

    printf("Enter number of subjects: ");
    scanf("%d", &student.subjects);

    student.marks = (float *)malloc(sizeof(float) * student.subjects);
    for (int i = 0; i < student.subjects; i++) {
        printf("Enter marks for subject %d: ", i + 1);
        scanf("%f", &student.marks[i]);
    }

    student.gpa10 = calculateGPA(student.subjects, student.marks);
    student.gpa4 = convertToGPA4(student.gpa10);

    fwrite(&student, sizeof(struct Student), 1, fp);
    fclose(fp);

    free(student.marks);

    printf("\nRecord Added Successfully!\n");
}

void viewStudents() {
    FILE *fp = fopen("students.dat", "rb");
    if (!fp) {
        printf("No records found.\n");
        return;
    }

    struct Student student;
    printf("\n===== Student Records =====\n");
    while (fread(&student, sizeof(struct Student), 1, fp)) {
        printf("\nStudent Name: %s\n", student.name);
        printf("Number of Subjects: %d\n", student.subjects);
        printf("GPA (10-scale): %.2f\n", student.gpa10);
        printf("GPA (4-scale): %.2f\n", student.gpa4);
    }
    fclose(fp);
}

float calculateGPA(int subjects, float marks[]) {
    float sum = 0;
    for (int i = 0; i < subjects; i++) {
        sum += marks[i];
    }
    return (sum / subjects) / 10.0;
}

float convertToGPA4(float gpa10) {
    return (gpa10 / 10.0) * 4.0;
}
