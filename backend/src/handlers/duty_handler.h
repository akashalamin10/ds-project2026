#ifndef DUTY_HANDLER_H
#define DUTY_HANDLER_H

#include "../../vendor/cJSON.h"

void handle_duty_add(int fd, cJSON* body);
void handle_duty_next(int fd);

#endif
