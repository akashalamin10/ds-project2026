#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include "response.h"
#include "../../vendor/cJSON.h"

static const char* status_text(int code) {
    switch (code) {
        case 200: return "OK";
        case 201: return "Created";
        case 204: return "No Content";
        case 400: return "Bad Request";
        case 404: return "Not Found";
        case 405: return "Method Not Allowed";
        case 500: return "Internal Server Error";
        default: return "OK";
    }
}

void send_response(int client_fd, int status_code, const char* content_type, const char* body) {
    size_t body_len = body ? strlen(body) : 0;
    char header[512];
    int header_len = snprintf(header, sizeof(header),
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %zu\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Access-Control-Allow-Methods: GET, POST, DELETE, PUT, OPTIONS\r\n"
        "Access-Control-Allow-Headers: Content-Type\r\n"
        "Connection: close\r\n"
        "\r\n",
        status_code, status_text(status_code), content_type, body_len);
    send(client_fd, header, header_len, 0);
    if (body_len > 0) send(client_fd, body, body_len, 0);
}

void send_json(int client_fd, int status_code, const char* json_body) {
    send_response(client_fd, status_code, "application/json", json_body);
}

void send_error(int client_fd, int status_code, const char* message) {
    cJSON* obj = cJSON_CreateObject();
    cJSON_AddStringToObject(obj, "error", message);
    char* str = cJSON_PrintUnformatted(obj);
    send_json(client_fd, status_code, str);
    free(str);
    cJSON_Delete(obj);
}
