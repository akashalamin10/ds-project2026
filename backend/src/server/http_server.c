#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <pthread.h>
#include "http_server.h"
#include "router.h"

#define BUFFER_SIZE 65536

typedef struct {
    int client_fd;
} ClientArgs;

static void parse_request_line(const char* line, char* method, char* path, char* query) {
    char raw_path[512];
    sscanf(line, "%7s %511s", method, raw_path);
    char* q = strchr(raw_path, '?');
    if (q) {
        *q = '\0';
        strncpy(query, q + 1, 511);
    } else {
        query[0] = '\0';
    }
    snprintf(path, 512, "%s", raw_path);
}

static void* handle_client(void* arg) {
    ClientArgs* args = (ClientArgs*)arg;
    int client_fd = args->client_fd;
    free(args);

    char buffer[BUFFER_SIZE];
    ssize_t total_read = 0;
    ssize_t n;
    int header_end = -1;
    int content_length = 0;

    while (total_read < BUFFER_SIZE - 1) {
        n = recv(client_fd, buffer + total_read, BUFFER_SIZE - 1 - total_read, 0);
        if (n <= 0) break;
        total_read += n;
        buffer[total_read] = '\0';
        char* marker = strstr(buffer, "\r\n\r\n");
        if (marker) {
            header_end = (int)(marker - buffer) + 4;
            char* cl = strstr(buffer, "Content-Length:");
            if (!cl) cl = strstr(buffer, "content-length:");
            if (cl) content_length = atoi(cl + 16);
            if (total_read - header_end >= content_length) break;
        }
    }

    if (header_end < 0) {
        close(client_fd);
        return NULL;
    }

    char method[8] = {0};
    char path[512] = {0};
    char query[512] = {0};
    char first_line[1024] = {0};
    sscanf(buffer, "%1023[^\r\n]", first_line);
    parse_request_line(first_line, method, path, query);

    char* body = buffer + header_end;

    router_handle(client_fd, method, path, query, body);

    close(client_fd);
    return NULL;
}

void http_server_start(int port) {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(1);
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(server_fd, 64) < 0) {
        perror("listen");
        exit(1);
    }

    printf("SYSTEM ONLINE :: listening on port %d\n", port);

    while (1) {
        struct sockaddr_in client_address;
        socklen_t client_len = sizeof(client_address);
        int client_fd = accept(server_fd, (struct sockaddr*)&client_address, &client_len);
        if (client_fd < 0) continue;

        ClientArgs* args = (ClientArgs*)malloc(sizeof(ClientArgs));
        args->client_fd = client_fd;

        pthread_t thread;
        pthread_create(&thread, NULL, handle_client, args);
        pthread_detach(thread);
    }
}
