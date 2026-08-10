#ifndef JSON_UTILS_H
#define JSON_UTILS_H

#include "../../vendor/cJSON.h"
#include "../models/student.h"

cJSON* student_to_json(const Student* s);
cJSON* students_to_json_array(Student** arr, int n);

#endif
