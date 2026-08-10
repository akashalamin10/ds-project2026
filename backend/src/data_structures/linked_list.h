#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "../models/student.h"

typedef struct LLNode {
    Student* data;
    struct LLNode* next;
} LLNode;

typedef struct {
    LLNode* head;
    LLNode* tail;
    int size;
} LinkedList;

LinkedList* ll_create(void);
void ll_push_back(LinkedList* list, Student* s);
int ll_remove_by_id(LinkedList* list, int id);
Student* ll_find_by_id(LinkedList* list, int id);
void ll_free(LinkedList* list);

#endif
