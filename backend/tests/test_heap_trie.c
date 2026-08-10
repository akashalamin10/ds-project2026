#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "../src/data_structures/heap.h"
#include "../src/data_structures/trie.h"

int main(void) {
    MaxHeap* heap = heap_create(4);
    Student* a = student_create(1, 10, "Nadia", "CSE", 3.2);
    Student* b = student_create(2, 11, "Nusrat", "CSE", 3.9);
    Student* c = student_create(3, 12, "Nabil", "EEE", 3.5);
    heap_insert(heap, a);
    heap_insert(heap, b);
    heap_insert(heap, c);
    Student* top = heap_extract_max(heap);
    assert(top == b);
    top = heap_extract_max(heap);
    assert(top == c);
    top = heap_extract_max(heap);
    assert(top == a);
    assert(heap_extract_max(heap) == NULL);

    TrieNode* root = trie_create();
    trie_insert(root, "Nadia", 1);
    trie_insert(root, "Nusrat", 2);
    trie_insert(root, "Nabil", 3);
    int ids[10];
    int count = trie_search_prefix(root, "Na", ids, 10);
    assert(count == 2);
    count = trie_search_prefix(root, "Nu", ids, 10);
    assert(count == 1);
    count = trie_search_prefix(root, "Zz", ids, 10);
    assert(count == 0);

    printf("ALL HEAP AND TRIE TESTS PASSED\n");

    heap_free(heap);
    trie_free(root);
    student_free(a);
    student_free(b);
    student_free(c);
    return 0;
}
