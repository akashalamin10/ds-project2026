#ifndef ROUTER_H
#define ROUTER_H

void router_handle(int client_fd, const char* method, const char* path, const char* query, const char* body);

#endif
