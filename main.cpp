/*
 * ============================================================
 *  School Management System
 *  Language : C
 *  File     : school_management.c
 *  Compiler : GCC  (gcc school_management.c -o school_management)
 *  Run      : ./school_management   (Linux/Mac)
 *             school_management.exe (Windows)
 * ============================================================
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* ── Constants ─────────────────────────────────────────────── */
#define MAX_STUDENTS 100
#define DATA_FILE    "students.dat"   /* binary file for persistence */

/* ── Student structure ──────────────────────────────────────── */
typedef struct {
    int  rollNumber;
    char firstName[50];
    char lastName[50];
    char course[50];
} Student;

/* ── In-memory store ────────────────────────────────────────── */
Student students[MAX_STUDENTS];
int     studentCount = 0;

/* ══════════════════════════════════════════════════════════════
 *  FILE HANDLING – load / save
 * ══════════════════════════════════════════════════════════════ */

/* Load all records from file into the array */
void loadFromFile(void)
{
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) {
        /* File does not exist yet – first run */
        return;
    }
    studentCount = 0;
    while (studentCount < MAX_STUDENTS &&
           fread(&students[studentCount], sizeof(Student), 1, fp) == 1) {
        studentCount++;
    }
    fclose(fp);
}

/* Save the entire array back to file (overwrite) */
void saveToFile(void)
{
    FILE *fp = fopen(DATA_FILE, "wb");
    if (fp == NULL) {
        printf("ERROR: Could not open file for writing.\n");
        return;
    }
    fwrite(students, sizeof(Student), studentCount, fp);
    fclose(fp);
}

/* ══════════════════════════════════════════════════════════════
 *  FEATURE 1 – Add a student record
 * ══════════════════════════════════════════════════════════════ */
void addStudent(void)
{
    if (studentCount >= MAX_STUDENTS) {
        printf("Database is full. Cannot add more students.\n");
        return;
    }

    Student s;

    printf("\n--- Add Student ---\n");
    printf("Enter Roll Number  : ");
    scanf("%d", &s.rollNumber);

    /* Check for duplicate roll number */
    int i;
    for (i = 0; i < studentCount; i++) {
        if (students[i].rollNumber == s.rollNumber) {
            printf("Roll Number %d already exists. Use Update to edit.\n",
                   s.rollNumber);
            return;
        }
    }

    printf("Enter First Name   : ");
    scanf(" %49[^\n]", s.firstName);

    printf("Enter Last Name    : ");
    scanf(" %49[^\n]", s.lastName);

    printf("Enter Course       : ");
    scanf(" %49[^\n]", s.course);

    students[studentCount++] = s;
    saveToFile();
    printf("Student added successfully!\n");
}

/* ══════════════════════════════════════════════════════════════
 *  FEATURE 2 – Display all records
 * ══════════════════════════════════════════════════════════════ */
void displayAllStudents(void)
{
    if (studentCount == 0) {
        printf("\nNo student records found.\n");
        return;
    }

    printf("\n%-10s %-15s %-15s %-20s\n",
           "Roll No.", "First Name", "Last Name", "Course");
    printf("------------------------------------------------------------\n");

    int i;
    for (i = 0; i < studentCount; i++) {
        printf("%-10d %-15s %-15s %-20s\n",
               students[i].rollNumber,
               students[i].firstName,
               students[i].lastName,
               students[i].course);
    }
    printf("------------------------------------------------------------\n");
    printf("Total records: %d\n", studentCount);
}

/* ══════════════════════════════════════════════════════════════
 *  FEATURE 3 – Search by roll number
 * ══════════════════════════════════════════════════════════════ */
void searchByRollNumber(void)
{
    int rollNumber, found = 0, i;

    printf("\n--- Search by Roll Number ---\n");
    printf("Enter Roll Number  : ");
    scanf("%d", &rollNumber);

    for (i = 0; i < studentCount; i++) {
        if (students[i].rollNumber == rollNumber) {
            printf("\nRecord Found:\n");
            printf("  Roll Number : %d\n",  students[i].rollNumber);
            printf("  First Name  : %s\n",  students[i].firstName);
            printf("  Last Name   : %s\n",  students[i].lastName);
            printf("  Course      : %s\n",  students[i].course);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("No student found with Roll Number %d.\n", rollNumber);
}

/* ══════════════════════════════════════════════════════════════
 *  FEATURE 3b – Search by first name
 * ══════════════════════════════════════════════════════════════ */
void searchByFirstName(void)
{
    char firstName[50];
    int  found = 0, i;

    printf("\n--- Search by First Name ---\n");
    printf("Enter First Name   : ");
    scanf(" %49[^\n]", firstName);

    for (i = 0; i < studentCount; i++) {
        if (strcmp(students[i].firstName, firstName) == 0) {
            printf("Roll: %-5d  Name: %s %s  Course: %s\n",
                   students[i].rollNumber,
                   students[i].firstName,
                   students[i].lastName,
                   students[i].course);
            found = 1;
        }
    }
    if (!found)
        printf("No student found with first name \"%s\".\n", firstName);
}

/* ══════════════════════════════════════════════════════════════
 *  FEATURE 4 – Update a student record
 * ══════════════════════════════════════════════════════════════ */
void updateStudent(void)
{
    int rollNumber, found = 0, i;

    printf("\n--- Update Student ---\n");
    printf("Enter Roll Number to update: ");
    scanf("%d", &rollNumber);

    for (i = 0; i < studentCount; i++) {
        if (students[i].rollNumber == rollNumber) {
            printf("Current: %s %s, Course: %s\n",
                   students[i].firstName,
                   students[i].lastName,
                   students[i].course);

            printf("Enter new First Name   : ");
            scanf(" %49[^\n]", students[i].firstName);

            printf("Enter new Last Name    : ");
            scanf(" %49[^\n]", students[i].lastName);

            printf("Enter new Course       : ");
            scanf(" %49[^\n]", students[i].course);

            saveToFile();
            printf("Student updated successfully.\n");
            found = 1;
            break;
        }
    }
    if (!found)
        printf("No student found with Roll Number %d.\n", rollNumber);
}

/* ══════════════════════════════════════════════════════════════
 *  FEATURE 5 – Delete a student record
 * ══════════════════════════════════════════════════════════════ */
void deleteStudent(void)
{
    int rollNumber, found = 0, i, j;

    printf("\n--- Delete Student ---\n");
    printf("Enter Roll Number to delete: ");
    scanf("%d", &rollNumber);

    for (i = 0; i < studentCount; i++) {
        if (students[i].rollNumber == rollNumber) {
            /* Shift remaining records left */
            for (j = i; j < studentCount - 1; j++)
                students[j] = students[j + 1];

            studentCount--;
            saveToFile();
            printf("Student with Roll Number %d deleted successfully.\n",
                   rollNumber);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("No student found with Roll Number %d.\n", rollNumber);
}

/* ══════════════════════════════════════════════════════════════
 *  Count helper (used inside menu)
 * ══════════════════════════════════════════════════════════════ */
void countStudents(void)
{
    printf("\nTotal number of students: %d\n", studentCount);
}

/* ══════════════════════════════════════════════════════════════
 *  MAIN – menu-driven interface
 * ══════════════════════════════════════════════════════════════ */
int main(void)
{
    int choice;

    /* Load existing data from file at startup */
    loadFromFile();

    do {
        printf("\n========================================\n");
        printf("       School Management System         \n");
        printf("========================================\n");
        printf("  1. Add Student\n");
        printf("  2. Display All Students\n");
        printf("  3. Search by Roll Number\n");
        printf("  4. Search by First Name\n");
        printf("  5. Update Student\n");
        printf("  6. Delete Student\n");
        printf("  7. Count Students\n");
        printf("  8. Exit\n");
        printf("========================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent();        break;
            case 2: displayAllStudents();break;
            case 3: searchByRollNumber();break;
            case 4: searchByFirstName(); break;
            case 5: updateStudent();     break;
            case 6: deleteStudent();     break;
            case 7: countStudents();     break;
            case 8: printf("\nExiting. Goodbye!\n"); break;
            default:printf("Invalid choice. Please enter 1-8.\n");
        }

    } while (choice != 8);

    return 0;
}
