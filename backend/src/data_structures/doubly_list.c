#include <stdlib.h>
#include <string.h>
#include "doubly_list.h"

DoublyList* dl_create(void) {
    DoublyList* list = (DoublyList*)malloc(sizeof(DoublyList));
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void dl_append(DoublyList* list, int student_id, const char* date, int present) {
    DLNode* node = (DLNode*)malloc(sizeof(DLNode));
    node->student_id = student_id;
    strncpy(node->date, date, DATE_LEN - 1);
    node->date[DATE_LEN - 1] = '\0';
    node->present = present;
    node->prev = list->tail;
    node->next = NULL;
    if (list->tail) list->tail->next = node;
    else list->head = node;
    list->tail = node;
    list->size++;
}

DLNode* dl_find_by_student(DoublyList* list, int student_id, int* out_count) {
    DLNode* cur = list->head;
    DLNode* first = NULL;
    int count = 0;
    while (cur) {
        if (cur->student_id == student_id) {
            if (!first) first = cur;
            count++;
        }
        cur = cur->next;
    }
    if (out_count) *out_count = count;
    return first;
}

void dl_free(DoublyList* list) {
    DLNode* cur = list->head;
    while (cur) {
        DLNode* next = cur->next;
        free(cur);
        cur = next;
    }
    free(list);
}
