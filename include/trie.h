#ifndef TRIE_H
#define TRIE_H

#include <stdbool.h>
#include <stddef.h>

#define ALPHABET_SIZE 128  // ASCII 문자 전체 범위 (0-127)
#define MAX_WORD_LENGTH 256

typedef enum {
    TRIE_SUCCESS = 0,
    TRIE_ERROR_NULL_POINTER = -1,
    TRIE_ERROR_MEMORY_ALLOCATION = -2,
    TRIE_ERROR_INVALID_INPUT = -3,
    TRIE_ERROR_WORD_NOT_FOUND = -4,
    TRIE_ERROR_WORD_TOO_LONG = -5
} TrieResult;

typedef struct TrieNode {
    struct TrieNode* children[ALPHABET_SIZE];
    bool is_end_of_word;
    char* value;  // 선택적 값 저장
    int frequency; // 단어 빈도수
} TrieNode;

typedef struct Trie {
    TrieNode* root;
    size_t word_count;
    size_t node_count;
    bool case_sensitive;
} Trie;

typedef struct TrieSearchResult {
    char** words;
    size_t count;
    size_t capacity;
} TrieSearchResult;

// 생성 및 소멸 함수
Trie* trie_create(bool case_sensitive);
void trie_destroy(Trie* trie);

// 기본 연산 함수
TrieResult trie_insert(Trie* trie, const char* word, const char* value);
bool trie_search(Trie* trie, const char* word);
const char* trie_get_value(Trie* trie, const char* word);
TrieResult trie_delete(Trie* trie, const char* word);

// 고급 검색 함수
TrieSearchResult* trie_prefix_search(Trie* trie, const char* prefix);
TrieSearchResult* trie_get_all_words(Trie* trie);
void trie_free_search_result(TrieSearchResult* result);

// 유틸리티 함수
size_t trie_get_word_count(const Trie* trie);
size_t trie_get_node_count(const Trie* trie);
void trie_print_statistics(const Trie* trie);
void trie_print_all_words(const Trie* trie);

// 파일 I/O 함수
TrieResult trie_save_to_file(const Trie* trie, const char* filename);
Trie* trie_load_from_file(const char* filename, bool case_sensitive);

// 자동완성 및 제안 함수
TrieSearchResult* trie_autocomplete(Trie* trie, const char* prefix, size_t max_suggestions);
TrieSearchResult* trie_fuzzy_search(Trie* trie, const char* word, int max_distance);

#endif // TRIE_H