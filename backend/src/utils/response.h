#ifndef RESPONSE_H
#define RESPONSE_H

void send_response(int client_fd, int status_code, const char* content_type, const char* body);
void send_json(int client_fd, int status_code, const char* json_body);
void send_error(int client_fd, int status_code, const char* message);

#endif
