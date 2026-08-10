#ifndef FIRESTORE_CLIENT_H
#define FIRESTORE_CLIENT_H

#include "../models/student.h"

void firestore_init(const char* project_id);
int firestore_is_enabled(void);
int firestore_upsert_student(const Student* s);
int firestore_delete_student(int id);
int firestore_list_students(Student*** out_array, int* out_count);

#endif
