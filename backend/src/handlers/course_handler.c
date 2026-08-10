#include <stdlib.h>
#include "course_handler.h"
#include "../store.h"
#include "../utils/response.h"
#include "../data_structures/graph.h"

void handle_course_list(int fd) {
    Store* store = store_get_instance();
    cJSON* array = cJSON_CreateArray();
    for (int i = 0; i < GRAPH_MAX_COURSES; i++) {
        if (store->courses->used[i]) {
            cJSON* item = cJSON_CreateObject();
            cJSON_AddNumberToObject(item, "id", i);
            cJSON_AddStringToObject(item, "name", store->courses->names[i]);
            cJSON_AddItemToArray(array, item);
        }
    }
    char* str = cJSON_PrintUnformatted(array);
    send_json(fd, 200, str);
    free(str);
    cJSON_Delete(array);
}

void handle_course_prereq_add(int fd, cJSON* body) {
    if (!body) {
        send_error(fd, 400, "invalid json body");
        return;
    }
    cJSON* course_id = cJSON_GetObjectItem(body, "course_id");
    cJSON* prereq_id = cJSON_GetObjectItem(body, "prereq_id");
    if (!cJSON_IsNumber(course_id) || !cJSON_IsNumber(prereq_id)) {
        send_error(fd, 400, "course_id and prereq_id are required");
        return;
    }
    Store* store = store_get_instance();
    graph_add_prereq(store->courses, course_id->valueint, prereq_id->valueint);
    send_json(fd, 201, "{\"linked\":true}");
}

void handle_course_prereq_chain(int fd, int course_id) {
    Store* store = store_get_instance();
    if (course_id < 0 || course_id >= GRAPH_MAX_COURSES || !store->courses->used[course_id]) {
        send_error(fd, 404, "course not found");
        return;
    }
    int ids[GRAPH_MAX_COURSES];
    int count = graph_bfs_chain(store->courses, course_id, ids, GRAPH_MAX_COURSES);
    cJSON* array = cJSON_CreateArray();
    for (int i = 0; i < count; i++) {
        cJSON* item = cJSON_CreateObject();
        cJSON_AddNumberToObject(item, "id", ids[i]);
        cJSON_AddStringToObject(item, "name", store->courses->names[ids[i]]);
        cJSON_AddItemToArray(array, item);
    }
    char* str = cJSON_PrintUnformatted(array);
    send_json(fd, 200, str);
    free(str);
    cJSON_Delete(array);
}
