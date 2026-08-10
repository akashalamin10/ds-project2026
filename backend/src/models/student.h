#ifndef STUDENT_H
#define STUDENT_H

#define NAME_LEN 64
#define DEPT_LEN 32

typedef struct Student {
    int id;
    int roll_no;
    char name[NAME_LEN];
    char department[DEPT_LEN];
    double gpa;
    int attendance_present;
    int attendance_total;
} Student;

Student* student_create(int id, int roll_no, const char* name, const char* department, double gpa);
void student_free(Student* s);
Student* student_clone(const Student* s);

#endif
