#include <stdlib.h>
#include "stack.h"

UndoStack* stack_create(void) {
    UndoStack* stack = (UndoStack*)malloc(sizeof(UndoStack));
    stack->top = NULL;
    stack->size = 0;
    return stack;
}

void stack_push(UndoStack* stack, int action_type, Student* snapshot) {
    StackNode* node = (StackNode*)malloc(sizeof(StackNode));
    node->action_type = action_type;
    node->snapshot = snapshot;
    node->next = stack->top;
    stack->top = node;
    stack->size++;
}

StackNode* stack_pop(UndoStack* stack) {
    if (!stack->top) return NULL;
    StackNode* node = stack->top;
    stack->top = node->next;
    stack->size--;
    return node;
}

int stack_is_empty(UndoStack* stack) {
    return stack->top == NULL;
}

void stack_free(UndoStack* stack) {
    StackNode* cur = stack->top;
    while (cur) {
        StackNode* next = cur->next;
        student_free(cur->snapshot);
        free(cur);
        cur = next;
    }
    free(stack);
}
