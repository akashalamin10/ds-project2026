#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "../src/data_structures/bst.h"
#include "../src/data_structures/hash_table.h"

int main(void) {
    BSTNode* root = NULL;
    Student* a = student_create(1, 50, "Alpha", "CSE", 3.5);
    Student* b = student_create(2, 20, "Beta", "EEE", 3.2);
    Student* c = student_create(3, 80, "Gamma", "BBA", 3.9);
    root = bst_insert(root, a);
    root = bst_insert(root, b);
    root = bst_insert(root, c);
    assert(bst_count(root) == 3);
    assert(bst_find(root, 20) == b);
    root = bst_delete(root, 20);
    assert(bst_count(root) == 2);
    assert(bst_find(root, 20) == NULL);

    HashTable* ht = ht_create();
    ht_insert(ht, a);
    ht_insert(ht, c);
    assert(ht_get(ht, 1) == a);
    assert(ht_get(ht, 3) == c);
    assert(ht_get(ht, 99) == NULL);
    assert(ht_remove(ht, 1) == 1);
    assert(ht_get(ht, 1) == NULL);

    printf("ALL BST AND HASH TABLE TESTS PASSED\n");

    bst_free(root);
    ht_free(ht);
    student_free(a);
    student_free(c);
    return 0;
}
