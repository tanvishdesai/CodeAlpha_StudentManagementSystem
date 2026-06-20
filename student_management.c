#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "students.dat"
#define MAX_NAME 50

typedef struct {
    int rollNo;
    char name[MAX_NAME];
    float marks;
} Student;

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int loadStudents(Student students[], int maxCount) {
    FILE *file = fopen(DATA_FILE, "rb");
    if (file == NULL) {
        return 0;
    }

    int count = (int)fread(students, sizeof(Student), (size_t)maxCount, file);
    fclose(file);
    return count;
}

int saveStudents(Student students[], int count) {
    FILE *file = fopen(DATA_FILE, "wb");
    if (file == NULL) {
        printf("Error: Unable to save data.\n");
        return 0;
    }

    fwrite(students, sizeof(Student), (size_t)count, file);
    fclose(file);
    return 1;
}

void displayAll(Student students[], int count) {
    if (count == 0) {
        printf("\nNo student records found.\n");
        return;
    }

    printf("\n--- Student Records ---\n");
    printf("%-8s %-25s %-8s\n", "Roll No", "Name", "Marks");
    printf("----------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-8d %-25s %-8.2f\n",
               students[i].rollNo,
               students[i].name,
               students[i].marks);
    }
}

void addStudent(Student students[], int *count, int maxCount) {
    if (*count >= maxCount) {
        printf("Error: Maximum student limit reached.\n");
        return;
    }

    Student newStudent;
    printf("\nEnter Roll Number: ");
    if (scanf("%d", &newStudent.rollNo) != 1) {
        clearInputBuffer();
        printf("Invalid input.\n");
        return;
    }
    clearInputBuffer();

    for (int i = 0; i < *count; i++) {
        if (students[i].rollNo == newStudent.rollNo) {
            printf("Error: Roll number already exists.\n");
            return;
        }
    }

    printf("Enter Name: ");
    if (fgets(newStudent.name, MAX_NAME, stdin) == NULL) {
        printf("Invalid input.\n");
        return;
    }
    newStudent.name[strcspn(newStudent.name, "\n")] = '\0';

    printf("Enter Marks: ");
    if (scanf("%f", &newStudent.marks) != 1) {
        clearInputBuffer();
        printf("Invalid input.\n");
        return;
    }
    clearInputBuffer();

    students[*count] = newStudent;
    (*count)++;

    if (saveStudents(students, *count)) {
        printf("Student added successfully.\n");
    }
}

void deleteStudent(Student students[], int *count) {
    if (*count == 0) {
        printf("\nNo records to delete.\n");
        return;
    }

    int rollNo;
    printf("\nEnter Roll Number to delete: ");
    if (scanf("%d", &rollNo) != 1) {
        clearInputBuffer();
        printf("Invalid input.\n");
        return;
    }
    clearInputBuffer();

    for (int i = 0; i < *count; i++) {
        if (students[i].rollNo == rollNo) {
            for (int j = i; j < *count - 1; j++) {
                students[j] = students[j + 1];
            }
            (*count)--;

            if (saveStudents(students, *count)) {
                printf("Student deleted successfully.\n");
            }
            return;
        }
    }

    printf("Student with roll number %d not found.\n", rollNo);
}

void updateStudent(Student students[], int count) {
    if (count == 0) {
        printf("\nNo records to update.\n");
        return;
    }

    int rollNo;
    printf("\nEnter Roll Number to update: ");
    if (scanf("%d", &rollNo) != 1) {
        clearInputBuffer();
        printf("Invalid input.\n");
        return;
    }
    clearInputBuffer();

    for (int i = 0; i < count; i++) {
        if (students[i].rollNo == rollNo) {
            printf("Enter New Name: ");
            if (fgets(students[i].name, MAX_NAME, stdin) == NULL) {
                printf("Invalid input.\n");
                return;
            }
            students[i].name[strcspn(students[i].name, "\n")] = '\0';

            printf("Enter New Marks: ");
            if (scanf("%f", &students[i].marks) != 1) {
                clearInputBuffer();
                printf("Invalid input.\n");
                return;
            }
            clearInputBuffer();

            if (saveStudents(students, count)) {
                printf("Student updated successfully.\n");
            }
            return;
        }
    }

    printf("Student with roll number %d not found.\n", rollNo);
}

void searchStudent(Student students[], int count) {
    if (count == 0) {
        printf("\nNo records to search.\n");
        return;
    }

    int rollNo;
    printf("\nEnter Roll Number to search: ");
    if (scanf("%d", &rollNo) != 1) {
        clearInputBuffer();
        printf("Invalid input.\n");
        return;
    }
    clearInputBuffer();

    for (int i = 0; i < count; i++) {
        if (students[i].rollNo == rollNo) {
            printf("\nRecord Found:\n");
            printf("Roll No : %d\n", students[i].rollNo);
            printf("Name    : %s\n", students[i].name);
            printf("Marks   : %.2f\n", students[i].marks);
            return;
        }
    }

    printf("Student with roll number %d not found.\n", rollNo);
}

void showMenu(void) {
    printf("\n=== Student Management System ===\n");
    printf("1. Add Student\n");
    printf("2. Delete Student\n");
    printf("3. Update Student\n");
    printf("4. Search Student\n");
    printf("5. Display All Students\n");
    printf("6. Exit\n");
    printf("Enter choice: ");
}

int main(void) {
    Student students[100];
    int count = loadStudents(students, 100);
    int choice;

    do {
        showMenu();
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Invalid input. Please enter a number.\n");
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                addStudent(students, &count, 100);
                break;
            case 2:
                deleteStudent(students, &count);
                break;
            case 3:
                updateStudent(students, count);
                break;
            case 4:
                searchStudent(students, count);
                break;
            case 5:
                displayAll(students, count);
                break;
            case 6:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 6);

    return 0;
}
