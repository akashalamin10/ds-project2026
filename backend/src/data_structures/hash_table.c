#include <stdlib.h>
#include "hash_table.h"

static unsigned int ht_hash(int id) {
    unsigned int x = (unsigned int)id;
    x = ((x >> 16) ^ x) * 0x45d9f3b;
    x = ((x >> 16) ^ x) * 0x45d9f3b;
    x = (x >> 16) ^ x;
    return x % HT_BUCKETS;
}

HashTable* ht_create(void) {
    HashTable* ht = (HashTable*)malloc(sizeof(HashTable));
    for (int i = 0; i < HT_BUCKETS; i++) ht->buckets[i] = NULL;
    ht->size = 0;
    return ht;
}

void ht_insert(HashTable* ht, Student* s) {
    unsigned int idx = ht_hash(s->id);
    HTNode* node = (HTNode*)malloc(sizeof(HTNode));
    node->data = s;
    node->next = ht->buckets[idx];
    ht->buckets[idx] = node;
    ht->size++;
}

Student* ht_get(HashTable* ht, int id) {
    unsigned int idx = ht_hash(id);
    HTNode* cur = ht->buckets[idx];
    while (cur) {
        if (cur->data->id == id) return cur->data;
        cur = cur->next;
    }
    return NULL;
}

int ht_remove(HashTable* ht, int id) {
    unsigned int idx = ht_hash(id);
    HTNode* cur = ht->buckets[idx];
    HTNode* prev = NULL;
    while (cur) {
        if (cur->data->id == id) {
            if (prev) prev->next = cur->next;
            else ht->buckets[idx] = cur->next;
            free(cur);
            ht->size--;
            return 1;
        }
        prev = cur;
        cur = cur->next;
    }
    return 0;
}

void ht_free(HashTable* ht) {
    for (int i = 0; i < HT_BUCKETS; i++) {
        HTNode* cur = ht->buckets[i];
        while (cur) {
            HTNode* next = cur->next;
            free(cur);
            cur = next;
        }
    }
    free(ht);
}
