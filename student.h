#ifndef STUDENT_H
#define STUDENT_H

#define MAX_NAME_LEN 100
#define MAX_DEPT_LEN 100
#define FILE_NAME "students.dat"

typedef struct {
    int roll_number;
    char name[MAX_NAME_LEN];
    char department[MAX_DEPT_LEN];
    int age;
    float marks;
} Student;

/* Core CRUD operations */
void add_student(void);
void display_all_students(void);
void search_student_by_roll(void);
void update_student_details(void);
void delete_student(void);

/* Helpers for console input & validation */
int is_roll_number_taken(int roll);
void flush_input(void);

#endif /* STUDENT_H */
