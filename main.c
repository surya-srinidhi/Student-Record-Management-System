#include <stdio.h>
#include <stdlib.h>
#include "student.h"

static int get_menu_choice(void) {
    char buf[50];
    int choice = -1;
    if (fgets(buf, sizeof(buf), stdin) != NULL) {
        sscanf(buf, "%d", &choice);
    }
    return choice;
}

int main(void) {
    int choice;

    while (1) {
        printf("\n============================================\n");
        printf("      STUDENT RECORD MANAGEMENT SYSTEM\n");
        printf("============================================\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student by Roll Number\n");
        printf("4. Update Student Details\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");
        printf("============================================\n");
        printf("Enter your choice (1-6): ");

        choice = get_menu_choice();

        switch (choice) {
            case 1:
                add_student();
                break;
            case 2:
                display_all_students();
                break;
            case 3:
                search_student_by_roll();
                break;
            case 4:
                update_student_details();
                break;
            case 5:
                delete_student();
                break;
            case 6:
                printf("\nExiting system. Goodbye!\n");
                return 0;
            default:
                printf("\n[ERROR] Choice must be between 1 and 6.\n");
                break;
        }
    }

    return 0;
}
