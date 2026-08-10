#ifndef STACK_H
#define STACK_H

#include "../models/student.h"

#define ACTION_ADD 1
#define ACTION_DELETE 2

typedef struct StackNode {
    int action_type;
    Student* snapshot;
    struct StackNode* next;
} StackNode;

typedef struct {
    StackNode* top;
    int size;
} UndoStack;

UndoStack* stack_create(void);
void stack_push(UndoStack* stack, int action_type, Student* snapshot);
StackNode* stack_pop(UndoStack* stack);
int stack_is_empty(UndoStack* stack);
void stack_free(UndoStack* stack);

#endif
