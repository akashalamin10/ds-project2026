#include <stdlib.h>
#include "bst.h"

static BSTNode* bst_node_create(Student* s) {
    BSTNode* node = (BSTNode*)malloc(sizeof(BSTNode));
    node->data = s;
    node->left = NULL;
    node->right = NULL;
    return node;
}

BSTNode* bst_insert(BSTNode* root, Student* s) {
    if (!root) return bst_node_create(s);
    if (s->roll_no < root->data->roll_no) root->left = bst_insert(root->left, s);
    else if (s->roll_no > root->data->roll_no) root->right = bst_insert(root->right, s);
    return root;
}

static BSTNode* bst_min_node(BSTNode* root) {
    BSTNode* cur = root;
    while (cur && cur->left) cur = cur->left;
    return cur;
}

BSTNode* bst_delete(BSTNode* root, int roll_no) {
    if (!root) return NULL;
    if (roll_no < root->data->roll_no) {
        root->left = bst_delete(root->left, roll_no);
    } else if (roll_no > root->data->roll_no) {
        root->right = bst_delete(root->right, roll_no);
    } else {
        if (!root->left) {
            BSTNode* right = root->right;
            free(root);
            return right;
        } else if (!root->right) {
            BSTNode* left = root->left;
            free(root);
            return left;
        }
        BSTNode* successor = bst_min_node(root->right);
        root->data = successor->data;
        root->right = bst_delete(root->right, successor->data->roll_no);
    }
    return root;
}

Student* bst_find(BSTNode* root, int roll_no) {
    if (!root) return NULL;
    if (roll_no == root->data->roll_no) return root->data;
    if (roll_no < root->data->roll_no) return bst_find(root->left, roll_no);
    return bst_find(root->right, roll_no);
}

void bst_inorder(BSTNode* root, Student** out_array, int* index) {
    if (!root) return;
    bst_inorder(root->left, out_array, index);
    out_array[*index] = root->data;
    (*index)++;
    bst_inorder(root->right, out_array, index);
}

int bst_count(BSTNode* root) {
    if (!root) return 0;
    return 1 + bst_count(root->left) + bst_count(root->right);
}

void bst_free(BSTNode* root) {
    if (!root) return;
    bst_free(root->left);
    bst_free(root->right);
    free(root);
}
