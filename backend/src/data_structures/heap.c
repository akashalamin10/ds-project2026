#include <stdlib.h>
#include "heap.h"

MaxHeap* heap_create(int capacity) {
    MaxHeap* heap = (MaxHeap*)malloc(sizeof(MaxHeap));
    heap->items = (Student**)malloc(sizeof(Student*) * capacity);
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

static void swap_students(Student** a, Student** b) {
    Student* tmp = *a;
    *a = *b;
    *b = tmp;
}

static void heapify_up(MaxHeap* heap, int idx) {
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        if (heap->items[parent]->gpa < heap->items[idx]->gpa) {
            swap_students(&heap->items[parent], &heap->items[idx]);
            idx = parent;
        } else break;
    }
}

static void heapify_down(MaxHeap* heap, int idx) {
    while (1) {
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;
        int largest = idx;
        if (left < heap->size && heap->items[left]->gpa > heap->items[largest]->gpa) largest = left;
        if (right < heap->size && heap->items[right]->gpa > heap->items[largest]->gpa) largest = right;
        if (largest == idx) break;
        swap_students(&heap->items[idx], &heap->items[largest]);
        idx = largest;
    }
}

void heap_insert(MaxHeap* heap, Student* s) {
    if (heap->size >= heap->capacity) return;
    heap->items[heap->size] = s;
    heapify_up(heap, heap->size);
    heap->size++;
}

Student* heap_extract_max(MaxHeap* heap) {
    if (heap->size == 0) return NULL;
    Student* max = heap->items[0];
    heap->size--;
    heap->items[0] = heap->items[heap->size];
    heapify_down(heap, 0);
    return max;
}

void heap_free(MaxHeap* heap) {
    free(heap->items);
    free(heap);
}
