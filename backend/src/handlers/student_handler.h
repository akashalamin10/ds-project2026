#ifndef STUDENT_HANDLER_H
#define STUDENT_HANDLER_H

#include "../../vendor/cJSON.h"

void handle_students_list(int fd);
void handle_students_get(int fd, int id);
void handle_students_create(int fd, cJSON* body);
void handle_students_delete(int fd, int id);
void handle_undo(int fd);

#endif
