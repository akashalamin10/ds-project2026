#ifndef ATTENDANCE_HANDLER_H
#define ATTENDANCE_HANDLER_H

#include "../../vendor/cJSON.h"

void handle_attendance_list(int fd, int student_id);
void handle_attendance_add(int fd, int student_id, cJSON* body);

#endif
