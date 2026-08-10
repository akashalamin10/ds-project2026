#ifndef DOUBLY_LIST_H
#define DOUBLY_LIST_H

#define DATE_LEN 16

typedef struct DLNode {
    int student_id;
    char date[DATE_LEN];
    int present;
    struct DLNode* prev;
    struct DLNode* next;
} DLNode;

typedef struct {
    DLNode* head;
    DLNode* tail;
    int size;
} DoublyList;

DoublyList* dl_create(void);
void dl_append(DoublyList* list, int student_id, const char* date, int present);
DLNode* dl_find_by_student(DoublyList* list, int student_id, int* out_count);
void dl_free(DoublyList* list);

#endif
