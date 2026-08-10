#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "trie.h"

static int char_index(char c) {
    c = tolower((unsigned char)c);
    if (c >= 'a' && c <= 'z') return c - 'a';
    if (c >= '0' && c <= '9') return 26 + (c - '0');
    return 36;
}

TrieNode* trie_create(void) {
    TrieNode* node = (TrieNode*)malloc(sizeof(TrieNode));
    for (int i = 0; i < TRIE_ALPHABET; i++) node->children[i] = NULL;
    node->is_end = 0;
    node->student_id = -1;
    return node;
}

void trie_insert(TrieNode* root, const char* name, int student_id) {
    TrieNode* cur = root;
    for (size_t i = 0; i < strlen(name); i++) {
        int idx = char_index(name[i]);
        if (!cur->children[idx]) cur->children[idx] = trie_create();
        cur = cur->children[idx];
    }
    cur->is_end = 1;
    cur->student_id = student_id;
}

static void collect(TrieNode* node, int* out_ids, int* count, int max_results) {
    if (!node || *count >= max_results) return;
    if (node->is_end) {
        out_ids[*count] = node->student_id;
        (*count)++;
    }
    for (int i = 0; i < TRIE_ALPHABET && *count < max_results; i++) {
        collect(node->children[i], out_ids, count, max_results);
    }
}

int trie_search_prefix(TrieNode* root, const char* prefix, int* out_ids, int max_results) {
    TrieNode* cur = root;
    for (size_t i = 0; i < strlen(prefix); i++) {
        int idx = char_index(prefix[i]);
        if (!cur->children[idx]) return 0;
        cur = cur->children[idx];
    }
    int count = 0;
    collect(cur, out_ids, &count, max_results);
    return count;
}

void trie_free(TrieNode* root) {
    if (!root) return;
    for (int i = 0; i < TRIE_ALPHABET; i++) trie_free(root->children[i]);
    free(root);
}
