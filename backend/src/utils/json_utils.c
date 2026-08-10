#include "json_utils.h"

cJSON* student_to_json(const Student* s) {
    cJSON* obj = cJSON_CreateObject();
    cJSON_AddNumberToObject(obj, "id", s->id);
    cJSON_AddNumberToObject(obj, "roll_no", s->roll_no);
    cJSON_AddStringToObject(obj, "name", s->name);
    cJSON_AddStringToObject(obj, "department", s->department);
    cJSON_AddNumberToObject(obj, "gpa", s->gpa);
    cJSON_AddNumberToObject(obj, "attendance_present", s->attendance_present);
    cJSON_AddNumberToObject(obj, "attendance_total", s->attendance_total);
    return obj;
}

cJSON* students_to_json_array(Student** arr, int n) {
    cJSON* array = cJSON_CreateArray();
    for (int i = 0; i < n; i++) {
        cJSON_AddItemToArray(array, student_to_json(arr[i]));
    }
    return array;
}
