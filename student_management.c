#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 50
#define FILE_NAME "students.dat"

// 1. Structure definition to store student details
struct Student {
    int rollNo;
    char name[50];
    float marks[3];
    float total;
    float average;
};

// Function prototypes using pointers
void calculateResult(struct Student *s);
void addStudents(struct Student *s, int *count);
void displayStudents(const struct Student *s, int count);
void searchStudent(const struct Student *s, int count);
void saveToFile(const struct Student *s, int count);
void loadFromFile(struct Student *s, int *count);

int main() {
    // 2. Array of structures to store details of students (supports at least 5+)
    struct Student students[MAX_STUDENTS];
    int count = 0;
    int choice;

    do {
        printf("\n=== Student Record and Result Management System ===\n");
        printf("1. Add Student Records (Enter at least 5)\n");
        printf("2. Display All Records\n");
        printf("3. Search Student by Roll Number\n");
        printf("4. Save Records to File\n");
        printf("5. Retrieve Records from File & Display\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudents(students, &count);
                break;
            case 2:
                displayStudents(students, count);
                break;
            case 3:
                searchStudent(students, count);
                break;
            case 4:
                saveToFile(students, count);
                break;
            case 5:
                loadFromFile(students, &count);
                displayStudents(students, count);
                break;
            case 6:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}

// 3 & 4. Calculate total and average using a structure pointer
void calculateResult(struct Student *s) {
    s->total = s->marks[0] + s->marks[1] + s->marks[2];
    s->average = s->total / 3.0f;
}

// Add student records using pointers
void addStudents(struct Student *s, int *count) {
    int n;
    printf("How many students do you want to add? (Recommended: at least 5): ");
    scanf("%d", &n);

    if (*count + n > MAX_STUDENTS) {
        printf("Cannot exceed maximum limit of %d students.\n", MAX_STUDENTS);
        return;
    }

    for (int i = 0; i < n; i++) {
        struct Student *curr = (s + *count); // Pointer arithmetic to access next slot
        printf("\n--- Enter details for Student %d ---\n", *count + 1);
        printf("Roll Number: ");
        scanf("%d", &curr->rollNo);

        printf("Name: ");
        scanf(" %[^\n]", curr->name); // Reads full name including spaces

        for (int j = 0; j < 3; j++) {
            printf("Marks in Subject %d: ", j + 1);
            scanf("%f", &curr->marks[j]);
        }

        calculateResult(curr);
        (*count)++;
    }
    printf("\nRecords added successfully!\n");
}

// Display all student records
void displayStudents(const struct Student *s, int count) {
    if (count == 0) {
        printf("\nNo records available to display.\n");
        return;
    }

    printf("\n%-10s %-20s %-8s %-8s %-8s %-10s %-10s\n", 
           "Roll No", "Name", "Sub 1", "Sub 2", "Sub 3", "Total", "Average");
    printf("------------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        const struct Student *curr = (s + i);
        printf("%-10d %-20s %-8.2f %-8.2f %-8.2f %-10.2f %-10.2f\n",
               curr->rollNo, curr->name,
               curr->marks[0], curr->marks[1], curr->marks[2],
               curr->total, curr->average);
    }
}

// Search for a specific student by roll number
void searchStudent(const struct Student *s, int count) {
    if (count == 0) {
        printf("\nNo records available to search.\n");
        return;
    }

    int targetRoll, found = 0;
    printf("Enter Roll Number to search: ");
    scanf("%d", &targetRoll);

    for (int i = 0; i < count; i++) {
        const struct Student *curr = (s + i);
        if (curr->rollNo == targetRoll) {
            printf("\n--- Student Found ---\n");
            printf("Roll No : %d\n", curr->rollNo);
            printf("Name    : %s\n", curr->name);
            printf("Marks   : %.2f, %.2f, %.2f\n", curr->marks[0], curr->marks[1], curr->marks[2]);
            printf("Total   : %.2f\n", curr->total);
            printf("Average : %.2f\n", curr->average);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student with Roll Number %d not found.\n", targetRoll);
    }
}

// 5. Save student records to a binary file
void saveToFile(const struct Student *s, int count) {
    if (count == 0) {
        printf("\nNo records to save.\n");
        return;
    }

    FILE *fp = fopen(FILE_NAME, "wb");
    if (fp == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }

    fwrite(&count, sizeof(int), 1, fp);
    fwrite(s, sizeof(struct Student), count, fp);
    fclose(fp);

    printf("\n%d record(s) successfully saved to '%s'.\n", count, FILE_NAME);
}

// 5. Retrieve student records from the file
void loadFromFile(struct Student *s, int *count) {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("\nNo saved file found ('%s'). Save records first.\n", FILE_NAME);
        return;
    }

    fread(count, sizeof(int), 1, fp);
    fread(s, sizeof(struct Student), *count, fp);
    fclose(fp);

    printf("\n%d record(s) successfully loaded from '%s'.\n", *count, FILE_NAME);
}
