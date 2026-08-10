#include <stdlib.h>
#include <string.h>
#include "student_handler.h"
#include "../store.h"
#include "../utils/json_utils.h"
#include "../utils/response.h"

void handle_students_list(int fd) {
    Store* store = store_get_instance();
    int n = bst_count(store->by_roll);
    Student** arr = (Student**)malloc(sizeof(Student*) * (n > 0 ? n : 1));
    int index = 0;
    bst_inorder(store->by_roll, arr, &index);
    cJSON* array = students_to_json_array(arr, n);
    char* str = cJSON_PrintUnformatted(array);
    send_json(fd, 200, str);
    free(str);
    cJSON_Delete(array);
    free(arr);
}

void handle_students_get(int fd, int id) {
    Store* store = store_get_instance();
    Student* s = ht_get(store->by_id, id);
    if (!s) {
        send_error(fd, 404, "student not found");
        return;
    }
    cJSON* obj = student_to_json(s);
    char* str = cJSON_PrintUnformatted(obj);
    send_json(fd, 200, str);
    free(str);
    cJSON_Delete(obj);
}

void handle_students_create(int fd, cJSON* body) {
    if (!body) {
        send_error(fd, 400, "invalid json body");
        return;
    }
    cJSON* roll = cJSON_GetObjectItem(body, "roll_no");
    cJSON* name = cJSON_GetObjectItem(body, "name");
    cJSON* dept = cJSON_GetObjectItem(body, "department");
    cJSON* gpa = cJSON_GetObjectItem(body, "gpa");
    if (!cJSON_IsNumber(roll) || !cJSON_IsString(name)) {
        send_error(fd, 400, "roll_no and name are required");
        return;
    }
    Store* store = store_get_instance();
    const char* dept_str = cJSON_IsString(dept) ? dept->valuestring : "General";
    double gpa_val = cJSON_IsNumber(gpa) ? gpa->valuedouble : 0.0;
    Student* s = store_add_student(store, roll->valueint, name->valuestring, dept_str, gpa_val, 1);
    cJSON* obj = student_to_json(s);
    char* str = cJSON_PrintUnformatted(obj);
    send_json(fd, 201, str);
    free(str);
    cJSON_Delete(obj);
}

void handle_students_delete(int fd, int id) {
    Store* store = store_get_instance();
    int result = store_delete_student(store, id, 1);
    if (!result) {
        send_error(fd, 404, "student not found");
        return;
    }
    send_json(fd, 200, "{\"deleted\":true}");
}

void handle_undo(int fd) {
    Store* store = store_get_instance();
    char message[128];
    int ok = store_undo(store, message, sizeof(message));
    cJSON* obj = cJSON_CreateObject();
    cJSON_AddBoolToObject(obj, "success", ok);
    cJSON_AddStringToObject(obj, "message", message);
    char* str = cJSON_PrintUnformatted(obj);
    send_json(fd, 200, str);
    free(str);
    cJSON_Delete(obj);
}
