#include <stdlib.h>
#include "search_handler.h"
#include "../store.h"
#include "../utils/json_utils.h"
#include "../utils/response.h"
#include "../data_structures/trie.h"

void handle_search(int fd, const char* prefix) {
    if (!prefix || prefix[0] == '\0') {
        send_error(fd, 400, "prefix query parameter is required");
        return;
    }
    Store* store = store_get_instance();
    int ids[TRIE_MAX_MATCHES];
    int count = trie_search_prefix(store->names, prefix, ids, TRIE_MAX_MATCHES);
    Student** matches = (Student**)malloc(sizeof(Student*) * (count > 0 ? count : 1));
    int found = 0;
    for (int i = 0; i < count; i++) {
        Student* s = ht_get(store->by_id, ids[i]);
        if (s) matches[found++] = s;
    }
    cJSON* array = students_to_json_array(matches, found);
    char* str = cJSON_PrintUnformatted(array);
    send_json(fd, 200, str);
    free(str);
    cJSON_Delete(array);
    free(matches);
}
