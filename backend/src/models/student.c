#include <stdlib.h>
#include <string.h>
#include "student.h"

Student* student_create(int id, int roll_no, const char* name, const char* department, double gpa) {
    Student* s = (Student*)malloc(sizeof(Student));
    s->id = id;
    s->roll_no = roll_no;
    strncpy(s->name, name, NAME_LEN - 1);
    s->name[NAME_LEN - 1] = '\0';
    strncpy(s->department, department, DEPT_LEN - 1);
    s->department[DEPT_LEN - 1] = '\0';
    s->gpa = gpa;
    s->attendance_present = 0;
    s->attendance_total = 0;
    return s;
}

void student_free(Student* s) {
    if (s) free(s);
}

Student* student_clone(const Student* s) {
    if (!s) return NULL;
    Student* c = (Student*)malloc(sizeof(Student));
    memcpy(c, s, sizeof(Student));
    return c;
}
