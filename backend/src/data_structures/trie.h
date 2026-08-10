#ifndef TRIE_H
#define TRIE_H

#define TRIE_ALPHABET 37
#define TRIE_MAX_MATCHES 64

typedef struct TrieNode {
    struct TrieNode* children[TRIE_ALPHABET];
    int is_end;
    int student_id;
} TrieNode;

TrieNode* trie_create(void);
void trie_insert(TrieNode* root, const char* name, int student_id);
int trie_search_prefix(TrieNode* root, const char* prefix, int* out_ids, int max_results);
void trie_free(TrieNode* root);

#endif
