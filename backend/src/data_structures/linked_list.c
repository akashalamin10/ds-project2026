#include <stdlib.h>
#include "linked_list.h"

LinkedList* ll_create(void) {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void ll_push_back(LinkedList* list, Student* s) {
    LLNode* node = (LLNode*)malloc(sizeof(LLNode));
    node->data = s;
    node->next = NULL;
    if (!list->head) {
        list->head = node;
        list->tail = node;
    } else {
        list->tail->next = node;
        list->tail = node;
    }
    list->size++;
}

int ll_remove_by_id(LinkedList* list, int id) {
    LLNode* cur = list->head;
    LLNode* prev = NULL;
    while (cur) {
        if (cur->data->id == id) {
            if (prev) prev->next = cur->next;
            else list->head = cur->next;
            if (cur == list->tail) list->tail = prev;
            free(cur);
            list->size--;
            return 1;
        }
        prev = cur;
        cur = cur->next;
    }
    return 0;
}

Student* ll_find_by_id(LinkedList* list, int id) {
    LLNode* cur = list->head;
    while (cur) {
        if (cur->data->id == id) return cur->data;
        cur = cur->next;
    }
    return NULL;
}

void ll_free(LinkedList* list) {
    LLNode* cur = list->head;
    while (cur) {
        LLNode* next = cur->next;
        free(cur);
        cur = next;
    }
    free(list);
}
