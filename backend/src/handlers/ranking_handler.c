#include <stdlib.h>
#include "ranking_handler.h"
#include "../store.h"
#include "../utils/json_utils.h"
#include "../utils/response.h"

void handle_rankings(int fd, int limit) {
    Store* store = store_get_instance();
    int n = bst_count(store->by_roll);
    if (n == 0) {
        send_json(fd, 200, "[]");
        return;
    }
    Student** arr = (Student**)malloc(sizeof(Student*) * n);
    int index = 0;
    bst_inorder(store->by_roll, arr, &index);

    MaxHeap* heap = heap_create(n);
    for (int i = 0; i < n; i++) heap_insert(heap, arr[i]);

    int result_size = limit > 0 && limit < n ? limit : n;
    Student** ranked = (Student**)malloc(sizeof(Student*) * result_size);
    for (int i = 0; i < result_size; i++) ranked[i] = heap_extract_max(heap);

    cJSON* array = students_to_json_array(ranked, result_size);
    char* str = cJSON_PrintUnformatted(array);
    send_json(fd, 200, str);
    free(str);
    cJSON_Delete(array);

    heap_free(heap);
    free(ranked);
    free(arr);
}
