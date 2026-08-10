#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include "../models/student.h"

#define HT_BUCKETS 128

typedef struct HTNode {
    Student* data;
    struct HTNode* next;
} HTNode;

typedef struct {
    HTNode* buckets[HT_BUCKETS];
    int size;
} HashTable;

HashTable* ht_create(void);
void ht_insert(HashTable* ht, Student* s);
Student* ht_get(HashTable* ht, int id);
int ht_remove(HashTable* ht, int id);
void ht_free(HashTable* ht);

#endif
