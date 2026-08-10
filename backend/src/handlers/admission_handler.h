#ifndef ADMISSION_HANDLER_H
#define ADMISSION_HANDLER_H

#include "../../vendor/cJSON.h"

void handle_admissions_list(int fd);
void handle_admissions_create(int fd, cJSON* body);
void handle_admissions_process(int fd);

#endif
