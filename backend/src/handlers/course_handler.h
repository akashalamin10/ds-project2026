#ifndef COURSE_HANDLER_H
#define COURSE_HANDLER_H

#include "../../vendor/cJSON.h"

void handle_course_list(int fd);
void handle_course_prereq_add(int fd, cJSON* body);
void handle_course_prereq_chain(int fd, int course_id);

#endif
