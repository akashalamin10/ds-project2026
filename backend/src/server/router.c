#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "router.h"
#include "../../vendor/cJSON.h"
#include "../utils/response.h"
#include "../handlers/student_handler.h"
#include "../handlers/attendance_handler.h"
#include "../handlers/admission_handler.h"
#include "../handlers/ranking_handler.h"
#include "../handlers/search_handler.h"
#include "../handlers/duty_handler.h"
#include "../handlers/course_handler.h"

#define MAX_SEGMENTS 8

static int split_path(const char* path, char segments[MAX_SEGMENTS][128]) {
    int count = 0;
    char buffer[512];
    strncpy(buffer, path, 511);
    buffer[511] = '\0';
    char* token = strtok(buffer, "/");
    while (token && count < MAX_SEGMENTS) {
        strncpy(segments[count], token, 127);
        segments[count][127] = '\0';
        count++;
        token = strtok(NULL, "/");
    }
    return count;
}

static void get_query_param(const char* query, const char* key, char* out, int out_len) {
    out[0] = '\0';
    if (!query || query[0] == '\0') return;
    char buffer[512];
    strncpy(buffer, query, 511);
    buffer[511] = '\0';
    char* token = strtok(buffer, "&");
    while (token) {
        char* eq = strchr(token, '=');
        if (eq) {
            *eq = '\0';
            if (strcmp(token, key) == 0) {
                strncpy(out, eq + 1, out_len - 1);
                out[out_len - 1] = '\0';
                return;
            }
        }
        token = strtok(NULL, "&");
    }
}

void router_handle(int client_fd, const char* method, const char* path, const char* query, const char* body) {
    if (strcmp(method, "OPTIONS") == 0) {
        send_response(client_fd, 204, "text/plain", "");
        return;
    }

    char segments[MAX_SEGMENTS][128];
    int seg_count = split_path(path, segments);

    cJSON* body_json = NULL;
    if (body && strlen(body) > 0) {
        body_json = cJSON_Parse(body);
    }

    if (seg_count >= 2 && strcmp(segments[0], "api") == 0 && strcmp(segments[1], "students") == 0) {
        if (seg_count == 2 && strcmp(method, "GET") == 0) {
            handle_students_list(client_fd);
        } else if (seg_count == 2 && strcmp(method, "POST") == 0) {
            handle_students_create(client_fd, body_json);
        } else if (seg_count == 3 && strcmp(method, "GET") == 0) {
            handle_students_get(client_fd, atoi(segments[2]));
        } else if (seg_count == 3 && strcmp(method, "DELETE") == 0) {
            handle_students_delete(client_fd, atoi(segments[2]));
        } else {
            send_error(client_fd, 405, "method not allowed");
        }
    } else if (seg_count == 2 && strcmp(segments[0], "api") == 0 && strcmp(segments[1], "undo") == 0 && strcmp(method, "POST") == 0) {
        handle_undo(client_fd);
    } else if (seg_count >= 3 && strcmp(segments[0], "api") == 0 && strcmp(segments[1], "attendance") == 0) {
        int student_id = atoi(segments[2]);
        if (strcmp(method, "GET") == 0) {
            handle_attendance_list(client_fd, student_id);
        } else if (strcmp(method, "POST") == 0) {
            handle_attendance_add(client_fd, student_id, body_json);
        } else {
            send_error(client_fd, 405, "method not allowed");
        }
    } else if (seg_count >= 2 && strcmp(segments[0], "api") == 0 && strcmp(segments[1], "admissions") == 0) {
        if (seg_count == 2 && strcmp(method, "GET") == 0) {
            handle_admissions_list(client_fd);
        } else if (seg_count == 2 && strcmp(method, "POST") == 0) {
            handle_admissions_create(client_fd, body_json);
        } else if (seg_count == 3 && strcmp(segments[2], "process") == 0 && strcmp(method, "POST") == 0) {
            handle_admissions_process(client_fd);
        } else {
            send_error(client_fd, 405, "method not allowed");
        }
    } else if (seg_count == 2 && strcmp(segments[0], "api") == 0 && strcmp(segments[1], "rankings") == 0 && strcmp(method, "GET") == 0) {
        char limit_str[16];
        get_query_param(query, "limit", limit_str, sizeof(limit_str));
        int limit = limit_str[0] ? atoi(limit_str) : 0;
        handle_rankings(client_fd, limit);
    } else if (seg_count == 2 && strcmp(segments[0], "api") == 0 && strcmp(segments[1], "search") == 0 && strcmp(method, "GET") == 0) {
        char prefix[128];
        get_query_param(query, "prefix", prefix, sizeof(prefix));
        handle_search(client_fd, prefix);
    } else if (seg_count >= 2 && strcmp(segments[0], "api") == 0 && strcmp(segments[1], "duty") == 0) {
        if (seg_count == 2 && strcmp(method, "POST") == 0) {
            handle_duty_add(client_fd, body_json);
        } else if (seg_count == 3 && strcmp(segments[2], "next") == 0 && strcmp(method, "GET") == 0) {
            handle_duty_next(client_fd);
        } else {
            send_error(client_fd, 405, "method not allowed");
        }
    } else if (seg_count >= 2 && strcmp(segments[0], "api") == 0 && strcmp(segments[1], "courses") == 0) {
        if (seg_count == 2 && strcmp(method, "GET") == 0) {
            handle_course_list(client_fd);
        } else if (seg_count == 3 && strcmp(segments[2], "prereq") == 0 && strcmp(method, "POST") == 0) {
            handle_course_prereq_add(client_fd, body_json);
        } else if (seg_count == 4 && strcmp(segments[3], "prereqs") == 0 && strcmp(method, "GET") == 0) {
            handle_course_prereq_chain(client_fd, atoi(segments[2]));
        } else {
            send_error(client_fd, 405, "method not allowed");
        }
    } else if (seg_count == 1 && strcmp(segments[0], "health") == 0 && strcmp(method, "GET") == 0) {
        send_json(client_fd, 200, "{\"status\":\"online\"}");
    } else if (seg_count == 0 && strcmp(method, "GET") == 0) {
        send_json(client_fd, 200,
            "{\"service\":\"Student Management System API\","
            "\"engine\":\"C\","
            "\"endpoints\":[\"/health\",\"/api/students\",\"/api/attendance/:id\","
            "\"/api/admissions\",\"/api/rankings\",\"/api/search\",\"/api/duty\","
            "\"/api/courses\",\"/api/undo\"]}");
    } else {
        send_error(client_fd, 404, "route not found");
    }

    if (body_json) cJSON_Delete(body_json);
}
