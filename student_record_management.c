/*
 * Student Record Management System
 * Mini Project - 26GE005 Problem Solving Using C
 * Concepts: structures, functions, pointers and binary file handling
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "students.dat"
#define TEMP_FILE "students.tmp"
#define NAME_LEN 50
#define DEPT_LEN 30

typedef struct {
    int rollNo;
    char name[NAME_LEN];
    char department[DEPT_LEN];
    int semester;
    float cgpa;
} Student;

int rollNoExists(int rollNo);
void addStudent(void);
void displayStudents(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);
void printStudent(const Student *s);
int readLine(const char *prompt, char *buffer, size_t size);
int readInt(const char *prompt, int *value);
int readFloat(const char *prompt, float *value);

int readLine(const char *prompt, char *buffer, size_t size) {
    size_t len;
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) return 0;
    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') buffer[len - 1] = '\0';
    else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
    return 1;
}

int readInt(const char *prompt, int *value) {
    char line[100], extra;
    if (!readLine(prompt, line, sizeof(line))) return 0;
    return sscanf(line, "%d %c", value, &extra) == 1;
}

int readFloat(const char *prompt, float *value) {
    char line[100], extra;
    if (!readLine(prompt, line, sizeof(line))) return 0;
    return sscanf(line, "%f %c", value, &extra) == 1;
}

int rollNoExists(int rollNo) {
    Student s;
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) return 0;
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNo == rollNo) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void printStudent(const Student *s) {
    printf("\n--------- STUDENT DETAILS ---------\n");
    printf("Roll number : %d\n", s->rollNo);
    printf("Name        : %s\n", s->name);
    printf("Department  : %s\n", s->department);
    printf("Semester    : %d\n", s->semester);
    printf("CGPA        : %.2f\n", s->cgpa);
    printf("-----------------------------------\n");
}

void addStudent(void) {
    Student s;
    FILE *fp;
    if (!readInt("Enter roll number: ", &s.rollNo) || s.rollNo <= 0) {
        printf("Invalid roll number.\n"); return;
    }
    if (rollNoExists(s.rollNo)) {
        printf("Error: roll number already exists.\n"); return;
    }
    if (!readLine("Enter student name: ", s.name, sizeof(s.name)) ||
        strlen(s.name) == 0) {
        printf("Invalid name.\n"); return;
    }
    if (!readLine("Enter department: ", s.department, sizeof(s.department)) ||
        strlen(s.department) == 0) {
        printf("Invalid department.\n"); return;
    }
    if (!readInt("Enter semester (1-8): ", &s.semester) ||
        s.semester < 1 || s.semester > 8) {
        printf("Semester must be between 1 and 8.\n"); return;
    }
    if (!readFloat("Enter CGPA (0-10): ", &s.cgpa) ||
        s.cgpa < 0.0f || s.cgpa > 10.0f) {
        printf("CGPA must be between 0 and 10.\n"); return;
    }
    fp = fopen(DATA_FILE, "ab");
    if (fp == NULL) {
        printf("Error: unable to open data file.\n"); return;
    }
    if (fwrite(&s, sizeof(Student), 1, fp) != 1)
        printf("Error: record could not be saved.\n");
    else
        printf("Student record added successfully.\n");
    fclose(fp);
}

void displayStudents(void) {
    Student s;
    int count = 0;
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) {
        printf("No student records found.\n"); return;
    }
    printf("\n%-10s %-24s %-18s %-10s %-6s\n",
           "Roll No", "Name", "Department", "Semester", "CGPA");
    printf("-----------------------------------------------------------------------\n");
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        printf("%-10d %-24s %-18s %-10d %-6.2f\n",
               s.rollNo, s.name, s.department, s.semester, s.cgpa);
        count++;
    }
    fclose(fp);
    printf("Total records: %d\n", count);
}

void searchStudent(void) {
    Student s;
    int rollNo, found = 0;
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) {
        printf("No student records found.\n"); return;
    }
    if (!readInt("Enter roll number to search: ", &rollNo)) {
        printf("Invalid roll number.\n"); fclose(fp); return;
    }
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNo == rollNo) {
            printStudent(&s); found = 1; break;
        }
    }
    fclose(fp);
    if (!found) printf("Student record not found.\n");
}

void updateStudent(void) {
    Student s;
    int rollNo, found = 0;
    float newCgpa;
    FILE *fp = fopen(DATA_FILE, "r+b");
    if (fp == NULL) {
        printf("No student records found.\n"); return;
    }
    if (!readInt("Enter roll number to update: ", &rollNo)) {
        printf("Invalid roll number.\n"); fclose(fp); return;
    }
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNo == rollNo) {
            if (!readFloat("Enter new CGPA (0-10): ", &newCgpa) ||
                newCgpa < 0.0f || newCgpa > 10.0f) {
                printf("Invalid CGPA. Update cancelled.\n");
            } else {
                s.cgpa = newCgpa;
                fseek(fp, -(long)sizeof(Student), SEEK_CUR);
                if (fwrite(&s, sizeof(Student), 1, fp) == 1)
                    printf("Student record updated successfully.\n");
                else
                    printf("Error while updating record.\n");
            }
            found = 1; break;
        }
    }
    fclose(fp);
    if (!found) printf("Student record not found.\n");
}

void deleteStudent(void) {
    Student s;
    int rollNo, found = 0;
    FILE *fp = fopen(DATA_FILE, "rb");
    FILE *temp;
    if (fp == NULL) {
        printf("No student records found.\n"); return;
    }
    if (!readInt("Enter roll number to delete: ", &rollNo)) {
        printf("Invalid roll number.\n"); fclose(fp); return;
    }
    temp = fopen(TEMP_FILE, "wb");
    if (temp == NULL) {
        printf("Error creating temporary file.\n"); fclose(fp); return;
    }
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNo == rollNo) found = 1;
        else fwrite(&s, sizeof(Student), 1, temp);
    }
    fclose(fp);
    fclose(temp);
    if (found) {
        if (remove(DATA_FILE) == 0 && rename(TEMP_FILE, DATA_FILE) == 0)
            printf("Student record deleted successfully.\n");
        else
            printf("Error replacing the data file.\n");
    } else {
        remove(TEMP_FILE);
        printf("Student record not found.\n");
    }
}

int main(void) {
    int choice;
    do {
        printf("\n===== STUDENT RECORD MANAGEMENT =====\n");
        printf("1. Add student\n");
        printf("2. Display all students\n");
        printf("3. Search student\n");
        printf("4. Update student CGPA\n");
        printf("5. Delete student\n");
        printf("6. Exit\n");
        if (!readInt("Enter your choice: ", &choice)) {
            printf("Invalid input. Enter a number.\n");
            continue;
        }
        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: printf("Thank you.\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 6);
    return 0;
}
