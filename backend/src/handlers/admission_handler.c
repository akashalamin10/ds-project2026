#include <stdlib.h>
#include "admission_handler.h"
#include "../store.h"
#include "../utils/response.h"

void handle_admissions_list(int fd) {
    Store* store = store_get_instance();
    cJSON* array = cJSON_CreateArray();
    QNode* cur = store->admissions->front;
    while (cur) {
        cJSON* item = cJSON_CreateObject();
        cJSON_AddNumberToObject(item, "applicant_id", cur->applicant_id);
        cJSON_AddStringToObject(item, "name", cur->name);
        cJSON_AddStringToObject(item, "department", cur->department);
        cJSON_AddNumberToObject(item, "gpa", cur->gpa);
        cJSON_AddItemToArray(array, item);
        cur = cur->next;
    }
    char* str = cJSON_PrintUnformatted(array);
    send_json(fd, 200, str);
    free(str);
    cJSON_Delete(array);
}

void handle_admissions_create(int fd, cJSON* body) {
    if (!body) {
        send_error(fd, 400, "invalid json body");
        return;
    }
    cJSON* name = cJSON_GetObjectItem(body, "name");
    cJSON* dept = cJSON_GetObjectItem(body, "department");
    cJSON* gpa = cJSON_GetObjectItem(body, "gpa");
    if (!cJSON_IsString(name)) {
        send_error(fd, 400, "name is required");
        return;
    }
    Store* store = store_get_instance();
    int applicant_id = store->next_applicant_id++;
    const char* dept_str = cJSON_IsString(dept) ? dept->valuestring : "General";
    double gpa_val = cJSON_IsNumber(gpa) ? gpa->valuedouble : 0.0;
    queue_enqueue(store->admissions, applicant_id, name->valuestring, dept_str, gpa_val);
    send_json(fd, 201, "{\"queued\":true}");
}

void handle_admissions_process(int fd) {
    Store* store = store_get_instance();
    QNode* node = queue_dequeue(store->admissions);
    if (!node) {
        send_error(fd, 404, "admission queue is empty");
        return;
    }
    Student* s = store_add_student(store, 1000 + node->applicant_id, node->name, node->department, node->gpa, 1);
    cJSON* obj = cJSON_CreateObject();
    cJSON_AddNumberToObject(obj, "id", s->id);
    cJSON_AddStringToObject(obj, "name", s->name);
    cJSON_AddNumberToObject(obj, "roll_no", s->roll_no);
    char* str = cJSON_PrintUnformatted(obj);
    send_json(fd, 201, str);
    free(str);
    cJSON_Delete(obj);
    free(node);
}
