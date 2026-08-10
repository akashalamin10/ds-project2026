#include <stdlib.h>
#include "duty_handler.h"
#include "../store.h"
#include "../utils/response.h"

void handle_duty_add(int fd, cJSON* body) {
    if (!body) {
        send_error(fd, 400, "invalid json body");
        return;
    }
    cJSON* name = cJSON_GetObjectItem(body, "name");
    if (!cJSON_IsString(name)) {
        send_error(fd, 400, "name is required");
        return;
    }
    Store* store = store_get_instance();
    int ok = cq_add(store->duty, name->valuestring);
    if (!ok) {
        send_error(fd, 400, "duty rotation is full");
        return;
    }
    send_json(fd, 201, "{\"added\":true}");
}

void handle_duty_next(int fd) {
    Store* store = store_get_instance();
    const char* name = cq_next(store->duty);
    if (!name) {
        send_error(fd, 404, "duty rotation is empty");
        return;
    }
    cJSON* obj = cJSON_CreateObject();
    cJSON_AddStringToObject(obj, "assigned", name);
    char* str = cJSON_PrintUnformatted(obj);
    send_json(fd, 200, str);
    free(str);
    cJSON_Delete(obj);
}
