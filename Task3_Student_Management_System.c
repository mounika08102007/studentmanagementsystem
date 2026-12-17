#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "students.dat"
#define TEMP_FILE "students_temp.dat"

typedef struct {
    int rollNo;
    char name[50];
    float marks;
} Student;

void addStudent(void);
void displayStudents(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);

int main(void) {
    int choice;

    do {
        printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            return 1;
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: printf("Exiting Student Management System.\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 6);

    return 0;
}

void addStudent(void) {
    Student s;
    FILE *fp = fopen(DATA_FILE, "ab");
    if (fp == NULL) {
        perror("Unable to open student file");
        return;
    }

    printf("Enter roll number: ");
    scanf("%d", &s.rollNo);
    printf("Enter student name (one word): ");
    scanf("%49s", s.name);
    printf("Enter marks: ");
    scanf("%f", &s.marks);

    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);
    printf("Student record added successfully.\n");
}

void displayStudents(void) {
    Student s;
    int found = 0;
    FILE *fp = fopen(DATA_FILE, "rb");

    if (fp == NULL) {
        printf("No student records found yet.\n");
        return;
    }

    printf("\n%-10s %-20s %-10s\n", "Roll No", "Name", "Marks");
    printf("------------------------------------------\n");
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        printf("%-10d %-20s %-10.2f\n", s.rollNo, s.name, s.marks);
        found = 1;
    }
    fclose(fp);

    if (!found) {
        printf("No student records found.\n");
    }
}

void searchStudent(void) {
    Student s;
    int roll, found = 0;
    FILE *fp = fopen(DATA_FILE, "rb");

    if (fp == NULL) {
        printf("No student records found yet.\n");
        return;
    }

    printf("Enter roll number to search: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNo == roll) {
            printf("Record found:\nRoll No: %d\nName: %s\nMarks: %.2f\n",
                   s.rollNo, s.name, s.marks);
            found = 1;
            break;
        }
    }
    fclose(fp);

    if (!found) {
        printf("Student not found.\n");
    }
}

void updateStudent(void) {
    Student s;
    int roll, found = 0;
    FILE *fp = fopen(DATA_FILE, "rb+");

    if (fp == NULL) {
        printf("No student records found yet.\n");
        return;
    }

    printf("Enter roll number to update: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNo == roll) {
            printf("Enter new name (one word): ");
            scanf("%49s", s.name);
            printf("Enter new marks: ");
            scanf("%f", &s.marks);

            fseek(fp, -(long)sizeof(Student), SEEK_CUR);
            fwrite(&s, sizeof(Student), 1, fp);
            found = 1;
            break;
        }
    }
    fclose(fp);

    printf(found ? "Student record updated successfully.\n"
                 : "Student not found.\n");
}

void deleteStudent(void) {
    Student s;
    int roll, found = 0;
    FILE *fp = fopen(DATA_FILE, "rb");
    FILE *temp;

    if (fp == NULL) {
        printf("No student records found yet.\n");
        return;
    }

    temp = fopen(TEMP_FILE, "wb");
    if (temp == NULL) {
        perror("Unable to create temporary file");
        fclose(fp);
        return;
    }

    printf("Enter roll number to delete: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNo == roll) {
            found = 1;
        } else {
            fwrite(&s, sizeof(Student), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    if (remove(DATA_FILE) != 0 || rename(TEMP_FILE, DATA_FILE) != 0) {
        printf("Error while updating the data file.\n");
        return;
    }

    printf(found ? "Student record deleted successfully.\n"
                 : "Student not found. No record was deleted.\n");
}
