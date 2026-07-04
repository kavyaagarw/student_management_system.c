/*
 * Project     : CodeAlpha_StudentManagementSystem
 * Author      : Kavya Agarwal
 * Description : A menu-driven Student Management System in C.
 *               Supports Add, Delete, Update, Search and Display of
 *               student records, using structures and file handling
 *               so data is stored permanently in "students.dat".
 * Internship  : CodeAlpha - C Programming Internship (Task 3)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "students.dat"

// Structure to hold a single student record
typedef struct {
    int rollNumber;
    char name[50];
    char course[30];
    float marks;
} Student;

// Function prototypes
void addStudent();
void displayAllStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
int studentExists(int rollNumber);

int main() {
    int choice;

    printf("=====================================\n");
    printf("     STUDENT MANAGEMENT SYSTEM\n");
    printf("=====================================\n");

    do {
        printf("\n----------- MAIN MENU -----------\n");
        printf("1. Add Student Record\n");
        printf("2. Display All Records\n");
        printf("3. Search Student by Roll Number\n");
        printf("4. Update Student Record\n");
        printf("5. Delete Student Record\n");
        printf("6. Exit\n");
        printf("----------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1: addStudent();        break;
            case 2: displayAllStudents();break;
            case 3: searchStudent();     break;
            case 4: updateStudent();     break;
            case 5: deleteStudent();     break;
            case 6: printf("Exiting program. Goodbye!\n"); break;
            default: printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 6);

    return 0;
}

// Adds a new student record and appends it to the data file
void addStudent() {
    Student s;
    FILE *fp = fopen(FILENAME, "ab");

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\n--- Add Student Record ---\n");
    printf("Enter Roll Number: ");
    scanf("%d", &s.rollNumber);

    if (studentExists(s.rollNumber)) {
        printf("A student with this roll number already exists!\n");
        fclose(fp);
        return;
    }

    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);
    printf("Enter Course: ");
    scanf(" %[^\n]", s.course);
    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);

    printf("Student record added successfully!\n");
}

// Displays every record currently stored in the file
void displayAllStudents() {
    Student s;
    FILE *fp = fopen(FILENAME, "rb");
    int found = 0;

    if (fp == NULL) {
        printf("\nNo records found. Please add a student first.\n");
        return;
    }

    printf("\n--- All Student Records ---\n");
    printf("%-10s %-20s %-15s %-8s\n", "Roll No", "Name", "Course", "Marks");
    printf("--------------------------------------------------------\n");

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        printf("%-10d %-20s %-15s %-8.2f\n", s.rollNumber, s.name, s.course, s.marks);
        found = 1;
    }

    if (!found) {
        printf("No student records available.\n");
    }

    fclose(fp);
}

// Searches for a student by roll number and prints the record if found
void searchStudent() {
    Student s;
    int rollNumber, found = 0;
    FILE *fp = fopen(FILENAME, "rb");

    if (fp == NULL) {
        printf("\nNo records found. Please add a student first.\n");
        return;
    }

    printf("\n--- Search Student ---\n");
    printf("Enter Roll Number to search: ");
    scanf("%d", &rollNumber);

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNumber == rollNumber) {
            printf("\nStudent Found:\n");
            printf("Roll Number : %d\n", s.rollNumber);
            printf("Name        : %s\n", s.name);
            printf("Course      : %s\n", s.course);
            printf("Marks       : %.2f\n", s.marks);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("No student found with Roll Number %d.\n", rollNumber);
    }

    fclose(fp);
}

// Updates the details of an existing student record
void updateStudent() {
    Student s;
    int rollNumber, found = 0;
    FILE *fp = fopen(FILENAME, "rb+");

    if (fp == NULL) {
        printf("\nNo records found. Please add a student first.\n");
        return;
    }

    printf("\n--- Update Student Record ---\n");
    printf("Enter Roll Number to update: ");
    scanf("%d", &rollNumber);

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNumber == rollNumber) {
            printf("Enter new Name: ");
            scanf(" %[^\n]", s.name);
            printf("Enter new Course: ");
            scanf(" %[^\n]", s.course);
            printf("Enter new Marks: ");
            scanf("%f", &s.marks);

            // Move file pointer back to the start of this record and rewrite it
            fseek(fp, -(long)sizeof(Student), SEEK_CUR);
            fwrite(&s, sizeof(Student), 1, fp);

            found = 1;
            printf("Student record updated successfully!\n");
            break;
        }
    }

    if (!found) {
        printf("No student found with Roll Number %d.\n", rollNumber);
    }

    fclose(fp);
}

// Deletes a student record by rewriting the file without that record
void deleteStudent() {
    Student s;
    int rollNumber, found = 0;
    FILE *fp = fopen(FILENAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if (fp == NULL) {
        printf("\nNo records found. Please add a student first.\n");
        if (temp != NULL) fclose(temp);
        return;
    }

    printf("\n--- Delete Student Record ---\n");
    printf("Enter Roll Number to delete: ");
    scanf("%d", &rollNumber);

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNumber == rollNumber) {
            found = 1;
            continue; // skip writing this record -> effectively deletes it
        }
        fwrite(&s, sizeof(Student), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove(FILENAME);
    rename("temp.dat", FILENAME);

    if (found) {
        printf("Student record deleted successfully!\n");
    } else {
        printf("No student found with Roll Number %d.\n", rollNumber);
    }
}

// Helper function: checks whether a roll number already exists in the file
int studentExists(int rollNumber) {
    Student s;
    FILE *fp = fopen(FILENAME, "rb");

    if (fp == NULL) return 0;

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNumber == rollNumber) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}
