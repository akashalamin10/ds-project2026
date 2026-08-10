#ifndef BST_H
#define BST_H

#include "../models/student.h"

typedef struct BSTNode {
    Student* data;
    struct BSTNode* left;
    struct BSTNode* right;
} BSTNode;

BSTNode* bst_insert(BSTNode* root, Student* s);
BSTNode* bst_delete(BSTNode* root, int roll_no);
Student* bst_find(BSTNode* root, int roll_no);
void bst_inorder(BSTNode* root, Student** out_array, int* index);
int bst_count(BSTNode* root);
void bst_free(BSTNode* root);

#endif
