#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

/* 
 * Safe input helpers to prevent console crashes/infinite loops 
 * if a user enters strings when numbers are expected.
 */
static int get_int(int *val) {
    char buf[100];
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return 0;
    }
    return sscanf(buf, "%d", val) == 1;
}

static int get_float(float *val) {
    char buf[100];
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return 0;
    }
    return sscanf(buf, "%f", val) == 1;
}

static void get_string(char *str, int max_len) {
    fgets(str, max_len, stdin);
    str[strcspn(str, "\n")] = '\0';
}

void flush_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Returns 1 if roll number already exists, 0 otherwise */
int is_roll_number_taken(int roll) {
    FILE *file = fopen(FILE_NAME, "rb");
    if (file == NULL) {
        return 0;
    }

    Student temp;
    int found = 0;
    while (fread(&temp, sizeof(Student), 1, file) == 1) {
        if (temp.roll_number == roll) {
            found = 1;
            break;
        }
    }

    fclose(file);
    return found;
}

void add_student(void) {
    FILE *file = fopen(FILE_NAME, "ab");
    if (file == NULL) {
        printf("\n[ERROR] Failed to open/create students database.\n");
        return;
    }

    Student s;
    printf("\n=== Add New Student ===\n");

    // Get Roll Number
    while (1) {
        printf("Enter Roll Number (positive integer): ");
        if (get_int(&s.roll_number)) {
            if (s.roll_number <= 0) {
                printf("[ERROR] Roll number must be positive.\n\n");
                continue;
            }
            if (is_roll_number_taken(s.roll_number)) {
                printf("[ERROR] Roll number %d is already registered.\n\n", s.roll_number);
                fclose(file);
                return;
            }
            break;
        } else {
            printf("[ERROR] Invalid number format.\n\n");
        }
    }

    // Get Name
    while (1) {
        printf("Enter Student Name: ");
        get_string(s.name, MAX_NAME_LEN);
        if (strlen(s.name) == 0) {
            printf("[ERROR] Name cannot be blank.\n\n");
        } else {
            break;
        }
    }

    // Get Department
    while (1) {
        printf("Enter Department: ");
        get_string(s.department, MAX_DEPT_LEN);
        if (strlen(s.department) == 0) {
            printf("[ERROR] Department cannot be blank.\n\n");
        } else {
            break;
        }
    }

    // Get Age
    while (1) {
        printf("Enter Age (1-120): ");
        if (get_int(&s.age)) {
            if (s.age <= 0 || s.age > 120) {
                printf("[ERROR] Age must be in range 1 to 120.\n\n");
            } else {
                break;
            }
        } else {
            printf("[ERROR] Invalid number format.\n\n");
        }
    }

    // Get Marks
    while (1) {
        printf("Enter Marks (0.0 - 100.0): ");
        if (get_float(&s.marks)) {
            if (s.marks < 0.0f || s.marks > 100.0f) {
                printf("[ERROR] Marks must be in range 0.0 to 100.0.\n\n");
            } else {
                break;
            }
        } else {
            printf("[ERROR] Invalid number format.\n\n");
        }
    }

    fwrite(&s, sizeof(Student), 1, file);
    fclose(file);

    printf("\n[SUCCESS] Student record added successfully!\n");
}

void display_all_students(void) {
    FILE *file = fopen(FILE_NAME, "rb");
    if (file == NULL) {
        printf("\n[INFO] No student records found. File does not exist.\n");
        return;
    }

    // Check if empty
    fseek(file, 0, SEEK_END);
    if (ftell(file) == 0) {
        printf("\n[INFO] No student records found. The database is empty.\n");
        fclose(file);
        return;
    }
    rewind(file);

    printf("\n============================================================================\n");
    printf("| %-10s | %-20s | %-20s | %-5s | %-8s |\n", "Roll No", "Name", "Department", "Age", "Marks");
    printf("============================================================================\n");

    Student s;
    int count = 0;
    while (fread(&s, sizeof(Student), 1, file) == 1) {
        printf("| %-10d | %-20s | %-20s | %-5d | %-8.2f |\n", 
               s.roll_number, s.name, s.department, s.age, s.marks);
        count++;
    }

    printf("============================================================================\n");
    printf("Total records: %d\n", count);

    fclose(file);
}

void search_student_by_roll(void) {
    FILE *file = fopen(FILE_NAME, "rb");
    if (file == NULL) {
        printf("\n[INFO] No records found. Database is empty.\n");
        return;
    }

    int search_roll;
    printf("\n=== Search Student ===\n");
    printf("Enter Roll Number: ");
    if (!get_int(&search_roll)) {
        printf("[ERROR] Invalid roll number format.\n");
        fclose(file);
        return;
    }

    Student s;
    int found = 0;
    while (fread(&s, sizeof(Student), 1, file) == 1) {
        if (s.roll_number == search_roll) {
            found = 1;
            printf("\n--- Student Found ---\n");
            printf("Roll Number : %d\n", s.roll_number);
            printf("Name        : %s\n", s.name);
            printf("Department  : %s\n", s.department);
            printf("Age         : %d\n", s.age);
            printf("Marks       : %.2f%%\n", s.marks);
            printf("---------------------\n");
            break;
        }
    }

    if (!found) {
        printf("\n[ERROR] Student with Roll Number %d not found.\n", search_roll);
    }

    fclose(file);
}

void update_student_details(void) {
    FILE *file = fopen(FILE_NAME, "r+b");
    if (file == NULL) {
        printf("\n[INFO] No records found. Database is empty.\n");
        return;
    }

    int search_roll;
    printf("\n=== Update Student Details ===\n");
    printf("Enter Roll Number: ");
    if (!get_int(&search_roll)) {
        printf("[ERROR] Invalid roll number format.\n");
        fclose(file);
        return;
    }

    Student s;
    int found = 0;
    long pos = 0;

    while (fread(&s, sizeof(Student), 1, file) == 1) {
        if (s.roll_number == search_roll) {
            found = 1;
            pos = ftell(file) - sizeof(Student);
            
            printf("\n--- Current Record ---\n");
            printf("Roll Number : %d\n", s.roll_number);
            printf("Name        : %s\n", s.name);
            printf("Department  : %s\n", s.department);
            printf("Age         : %d\n", s.age);
            printf("Marks       : %.2f%%\n", s.marks);
            printf("----------------------\n\n");
            break;
        }
    }

    if (!found) {
        printf("[ERROR] Student with Roll Number %d not found.\n", search_roll);
        fclose(file);
        return;
    }

    printf("Enter New Details for Roll Number %d:\n", search_roll);
    
    while (1) {
        printf("Enter New Name: ");
        get_string(s.name, MAX_NAME_LEN);
        if (strlen(s.name) == 0) {
            printf("[ERROR] Name cannot be blank.\n\n");
        } else {
            break;
        }
    }

    while (1) {
        printf("Enter New Department: ");
        get_string(s.department, MAX_DEPT_LEN);
        if (strlen(s.department) == 0) {
            printf("[ERROR] Department cannot be blank.\n\n");
        } else {
            break;
        }
    }

    while (1) {
        printf("Enter New Age (1-120): ");
        if (get_int(&s.age)) {
            if (s.age <= 0 || s.age > 120) {
                printf("[ERROR] Age must be in range 1 to 120.\n\n");
            } else {
                break;
            }
        } else {
            printf("[ERROR] Invalid number format.\n\n");
        }
    }

    while (1) {
        printf("Enter New Marks (0.0 - 100.0): ");
        if (get_float(&s.marks)) {
            if (s.marks < 0.0f || s.marks > 100.0f) {
                printf("[ERROR] Marks must be in range 0.0 to 100.0.\n\n");
            } else {
                break;
            }
        } else {
            printf("[ERROR] Invalid number format.\n\n");
        }
    }

    fseek(file, pos, SEEK_SET);
    fwrite(&s, sizeof(Student), 1, file);
    fclose(file);

    printf("\n[SUCCESS] Student details updated successfully!\n");
}

void delete_student(void) {
    FILE *file = fopen(FILE_NAME, "rb");
    if (file == NULL) {
        printf("\n[INFO] No records found. Database is empty.\n");
        return;
    }

    int search_roll;
    printf("\n=== Delete Student Record ===\n");
    printf("Enter Roll Number to delete: ");
    if (!get_int(&search_roll)) {
        printf("[ERROR] Invalid roll number format.\n");
        fclose(file);
        return;
    }

    if (!is_roll_number_taken(search_roll)) {
        printf("\n[ERROR] Student with Roll Number %d not found.\n", search_roll);
        fclose(file);
        return;
    }

    FILE *temp_file = fopen("temp.dat", "wb");
    if (temp_file == NULL) {
        printf("\n[ERROR] Failed to execute deletion process.\n");
        fclose(file);
        return;
    }

    Student temp;
    int deleted = 0;

    while (fread(&temp, sizeof(Student), 1, file) == 1) {
        if (temp.roll_number == search_roll) {
            deleted = 1;
        } else {
            fwrite(&temp, sizeof(Student), 1, temp_file);
        }
    }

    fclose(file);
    fclose(temp_file);

    if (deleted) {
        remove(FILE_NAME);
        rename("temp.dat", FILE_NAME);
        printf("\n[SUCCESS] Student record with Roll Number %d has been deleted.\n", search_roll);
    } else {
        remove("temp.dat");
        printf("\n[ERROR] Student with Roll Number %d not found.\n", search_roll);
    }
}
