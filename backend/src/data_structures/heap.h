#ifndef HEAP_H
#define HEAP_H

#include "../models/student.h"

typedef struct {
    Student** items;
    int size;
    int capacity;
} MaxHeap;

MaxHeap* heap_create(int capacity);
void heap_insert(MaxHeap* heap, Student* s);
Student* heap_extract_max(MaxHeap* heap);
void heap_free(MaxHeap* heap);

#endif
