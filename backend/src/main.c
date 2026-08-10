#include <stdio.h>
#include <stdlib.h>
#include "store.h"
#include "server/http_server.h"
#include "services/firestore_client.h"

int main(int argc, char** argv) {
    int port = 8080;
    if (argc > 1) port = atoi(argv[1]);
    const char* env_port = getenv("PORT");
    if (env_port) port = atoi(env_port);

    const char* firestore_project = getenv("FIRESTORE_PROJECT_ID");
    if (firestore_project) {
        firestore_init(firestore_project);
        printf("PERSISTENCE :: Firestore enabled for project %s\n", firestore_project);
    } else {
        printf("PERSISTENCE :: FIRESTORE_PROJECT_ID not set, running in-memory only\n");
    }

    Store* store = store_create();
    store_set_instance(store);
    store_load(store);

    printf("CORE INITIALIZED :: data structures loaded\n");
    printf("STUDENT MANAGEMENT SYSTEM :: C ENGINE ACTIVE\n");

    http_server_start(port);

    return 0;
}
