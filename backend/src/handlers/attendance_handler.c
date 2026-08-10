#include <stdlib.h>
#include "attendance_handler.h"
#include "../store.h"
#include "../utils/response.h"

void handle_attendance_list(int fd, int student_id) {
    Store* store = store_get_instance();
    cJSON* array = cJSON_CreateArray();
    DLNode* cur = store->attendance->head;
    while (cur) {
        if (cur->student_id == student_id) {
            cJSON* item = cJSON_CreateObject();
            cJSON_AddStringToObject(item, "date", cur->date);
            cJSON_AddBoolToObject(item, "present", cur->present);
            cJSON_AddItemToArray(array, item);
        }
        cur = cur->next;
    }
    char* str = cJSON_PrintUnformatted(array);
    send_json(fd, 200, str);
    free(str);
    cJSON_Delete(array);
}

void handle_attendance_add(int fd, int student_id, cJSON* body) {
    if (!body) {
        send_error(fd, 400, "invalid json body");
        return;
    }
    cJSON* date = cJSON_GetObjectItem(body, "date");
    cJSON* present = cJSON_GetObjectItem(body, "present");
    if (!cJSON_IsString(date)) {
        send_error(fd, 400, "date is required");
        return;
    }
    Store* store = store_get_instance();
    Student* s = ht_get(store->by_id, student_id);
    if (!s) {
        send_error(fd, 404, "student not found");
        return;
    }
    int present_val = cJSON_IsBool(present) ? cJSON_IsTrue(present) : 1;
    dl_append(store->attendance, student_id, date->valuestring, present_val);
    s->attendance_total++;
    if (present_val) s->attendance_present++;
    send_json(fd, 201, "{\"added\":true}");
}
