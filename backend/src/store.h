#ifndef STORE_H
#define STORE_H

#include "data_structures/linked_list.h"
#include "data_structures/doubly_list.h"
#include "data_structures/stack.h"
#include "data_structures/queue.h"
#include "data_structures/circular_queue.h"
#include "data_structures/bst.h"
#include "data_structures/heap.h"
#include "data_structures/hash_table.h"
#include "data_structures/trie.h"
#include "data_structures/graph.h"

typedef struct {
    HashTable* by_id;
    BSTNode* by_roll;
    LinkedList* enrollment;
    DoublyList* attendance;
    UndoStack* undo;
    AdmissionQueue* admissions;
    DutyRotation* duty;
    TrieNode* names;
    CourseGraph* courses;
    int next_student_id;
    int next_applicant_id;
} Store;

Store* store_create(void);
void store_seed(Store* store);
void store_load(Store* store);
Store* store_get_instance(void);
void store_set_instance(Store* store);
Student* store_add_student(Store* store, int roll_no, const char* name, const char* department, double gpa, int push_undo);
int store_delete_student(Store* store, int id, int push_undo);
int store_undo(Store* store, char* message, int message_len);

#endif
