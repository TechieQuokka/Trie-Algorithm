#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/trie.h"

// 내부 헬퍼 함수들
static TrieNode* create_node(void);
static void destroy_node(TrieNode* node);
static char normalize_char(char c, bool case_sensitive);
static bool is_valid_ascii(const char* word);
static void collect_words(TrieNode* node, char* prefix, int depth, TrieSearchResult* result);
static bool add_word_to_result(TrieSearchResult* result, const char* word);
static int calculate_edit_distance(const char* str1, const char* str2);

// 노드 생성
static TrieNode* create_node(void) {
    TrieNode* node = (TrieNode*)calloc(1, sizeof(TrieNode));
    if (!node) return NULL;

    node->is_end_of_word = false;
    node->value = NULL;
    node->frequency = 0;

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        node->children[i] = NULL;
    }

    return node;
}

// 노드 소멸
static void destroy_node(TrieNode* node) {
    if (!node) return;

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i]) {
            destroy_node(node->children[i]);
        }
    }

    if (node->value) {
        free(node->value);
    }

    free(node);
}

// 문자 정규화 (대소문자 처리)
static char normalize_char(char c, bool case_sensitive) {
    if (!case_sensitive && c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    }
    return c;
}

// ASCII 유효성 검사
static bool is_valid_ascii(const char* word) {
    if (!word) return false;

    for (int i = 0; word[i] != '\0'; i++) {
        if ((unsigned char)word[i] >= ALPHABET_SIZE) {
            return false;
        }
    }
    return true;
}

// Trie 생성
Trie* trie_create(bool case_sensitive) {
    Trie* trie = (Trie*)malloc(sizeof(Trie));
    if (!trie) return NULL;

    trie->root = create_node();
    if (!trie->root) {
        free(trie);
        return NULL;
    }

    trie->word_count = 0;
    trie->node_count = 1;
    trie->case_sensitive = case_sensitive;

    return trie;
}

// Trie 소멸
void trie_destroy(Trie* trie) {
    if (!trie) return;

    destroy_node(trie->root);
    free(trie);
}

// 단어 삽입
TrieResult trie_insert(Trie* trie, const char* word, const char* value) {
    if (!trie || !word) {
        return TRIE_ERROR_NULL_POINTER;
    }

    if (!is_valid_ascii(word)) {
        return TRIE_ERROR_INVALID_INPUT;
    }

    if (strlen(word) > MAX_WORD_LENGTH) {
        return TRIE_ERROR_WORD_TOO_LONG;
    }

    TrieNode* current = trie->root;

    for (int i = 0; word[i] != '\0'; i++) {
        char c = normalize_char(word[i], trie->case_sensitive);
        int index = (unsigned char)c;

        if (!current->children[index]) {
            current->children[index] = create_node();
            if (!current->children[index]) {
                return TRIE_ERROR_MEMORY_ALLOCATION;
            }
            trie->node_count++;
        }

        current = current->children[index];
    }

    if (!current->is_end_of_word) {
        trie->word_count++;
    }

    current->is_end_of_word = true;
    current->frequency++;

    // 값 설정
    if (value) {
        if (current->value) {
            free(current->value);
        }
        current->value = (char*)malloc(strlen(value) + 1);
        if (!current->value) {
            return TRIE_ERROR_MEMORY_ALLOCATION;
        }
        strcpy(current->value, value);
    }

    return TRIE_SUCCESS;
}

// 단어 검색
bool trie_search(Trie* trie, const char* word) {
    if (!trie || !word || !is_valid_ascii(word)) {
        return false;
    }

    TrieNode* current = trie->root;

    for (int i = 0; word[i] != '\0'; i++) {
        char c = normalize_char(word[i], trie->case_sensitive);
        int index = (unsigned char)c;

        if (!current->children[index]) {
            return false;
        }

        current = current->children[index];
    }

    return current->is_end_of_word;
}

// 값 가져오기
const char* trie_get_value(Trie* trie, const char* word) {
    if (!trie || !word || !is_valid_ascii(word)) {
        return NULL;
    }

    TrieNode* current = trie->root;

    for (int i = 0; word[i] != '\0'; i++) {
        char c = normalize_char(word[i], trie->case_sensitive);
        int index = (unsigned char)c;

        if (!current->children[index]) {
            return NULL;
        }

        current = current->children[index];
    }

    return current->is_end_of_word ? current->value : NULL;
}

// 단어 삭제
TrieResult trie_delete(Trie* trie, const char* word) {
    if (!trie || !word) {
        return TRIE_ERROR_NULL_POINTER;
    }

    if (!is_valid_ascii(word)) {
        return TRIE_ERROR_INVALID_INPUT;
    }

    if (!trie_search(trie, word)) {
        return TRIE_ERROR_WORD_NOT_FOUND;
    }

    TrieNode* current = trie->root;

    // 단어의 끝 노드까지 이동
    for (int i = 0; word[i] != '\0'; i++) {
        char c = normalize_char(word[i], trie->case_sensitive);
        int index = (unsigned char)c;
        current = current->children[index];
    }

    current->is_end_of_word = false;
    current->frequency = 0;

    if (current->value) {
        free(current->value);
        current->value = NULL;
    }

    trie->word_count--;

    return TRIE_SUCCESS;
}

// 검색 결과에 단어 추가
static bool add_word_to_result(TrieSearchResult* result, const char* word) {
    if (result->count >= result->capacity) {
        size_t new_capacity = result->capacity == 0 ? 10 : result->capacity * 2;
        char** new_words = (char**)realloc(result->words, new_capacity * sizeof(char*));
        if (!new_words) return false;

        result->words = new_words;
        result->capacity = new_capacity;
    }

    result->words[result->count] = (char*)malloc(strlen(word) + 1);
    if (!result->words[result->count]) return false;

    strcpy(result->words[result->count], word);
    result->count++;

    return true;
}

// 단어 수집 (DFS)
static void collect_words(TrieNode* node, char* prefix, int depth, TrieSearchResult* result) {
    if (!node) return;

    if (node->is_end_of_word) {
        prefix[depth] = '\0';
        add_word_to_result(result, prefix);
    }

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i]) {
            prefix[depth] = (char)i;
            collect_words(node->children[i], prefix, depth + 1, result);
        }
    }
}

// 접두사 검색
TrieSearchResult* trie_prefix_search(Trie* trie, const char* prefix) {
    if (!trie || !prefix || !is_valid_ascii(prefix)) {
        return NULL;
    }

    TrieSearchResult* result = (TrieSearchResult*)calloc(1, sizeof(TrieSearchResult));
    if (!result) return NULL;

    TrieNode* current = trie->root;

    // 접두사까지 이동
    for (int i = 0; prefix[i] != '\0'; i++) {
        char c = normalize_char(prefix[i], trie->case_sensitive);
        int index = (unsigned char)c;

        if (!current->children[index]) {
            return result; // 빈 결과 반환
        }

        current = current->children[index];
    }

    // 접두사 노드부터 모든 단어 수집
    char word_buffer[MAX_WORD_LENGTH];
    strcpy(word_buffer, prefix);
    collect_words(current, word_buffer, strlen(prefix), result);

    return result;
}

// 모든 단어 가져오기
TrieSearchResult* trie_get_all_words(Trie* trie) {
    if (!trie) return NULL;

    TrieSearchResult* result = (TrieSearchResult*)calloc(1, sizeof(TrieSearchResult));
    if (!result) return NULL;

    char word_buffer[MAX_WORD_LENGTH];
    collect_words(trie->root, word_buffer, 0, result);

    return result;
}

// 검색 결과 메모리 해제
void trie_free_search_result(TrieSearchResult* result) {
    if (!result) return;

    for (size_t i = 0; i < result->count; i++) {
        free(result->words[i]);
    }

    free(result->words);
    free(result);
}

// 단어 수 반환
size_t trie_get_word_count(const Trie* trie) {
    return trie ? trie->word_count : 0;
}

// 노드 수 반환
size_t trie_get_node_count(const Trie* trie) {
    return trie ? trie->node_count : 0;
}

// 통계 출력
void trie_print_statistics(const Trie* trie) {
    if (!trie) {
        printf("Trie is NULL\n");
        return;
    }

    printf("=== Trie Statistics ===\n");
    printf("Word Count: %zu\n", trie->word_count);
    printf("Node Count: %zu\n", trie->node_count);
    printf("Case Sensitive: %s\n", trie->case_sensitive ? "Yes" : "No");
    printf("Memory Usage: ~%zu bytes\n", trie->node_count * sizeof(TrieNode));
    printf("=======================\n");
}

// 모든 단어 출력
void trie_print_all_words(const Trie* trie) {
    if (!trie) {
        printf("Trie is NULL\n");
        return;
    }

    TrieSearchResult* result = trie_get_all_words((Trie*)trie);
    if (!result) {
        printf("Error getting words\n");
        return;
    }

    printf("=== All Words in Trie ===\n");
    for (size_t i = 0; i < result->count; i++) {
        printf("%zu: %s\n", i + 1, result->words[i]);
    }
    printf("Total: %zu words\n", result->count);
    printf("========================\n");

    trie_free_search_result(result);
}

// 파일에 저장
TrieResult trie_save_to_file(const Trie* trie, const char* filename) {
    if (!trie || !filename) {
        return TRIE_ERROR_NULL_POINTER;
    }

    FILE* file = fopen(filename, "w");
    if (!file) {
        return TRIE_ERROR_INVALID_INPUT;
    }

    TrieSearchResult* result = trie_get_all_words((Trie*)trie);
    if (!result) {
        fclose(file);
        return TRIE_ERROR_MEMORY_ALLOCATION;
    }

    for (size_t i = 0; i < result->count; i++) {
        fprintf(file, "%s\n", result->words[i]);
    }

    fclose(file);
    trie_free_search_result(result);

    return TRIE_SUCCESS;
}

// 파일에서 로드
Trie* trie_load_from_file(const char* filename, bool case_sensitive) {
    if (!filename) return NULL;

    FILE* file = fopen(filename, "r");
    if (!file) return NULL;

    Trie* trie = trie_create(case_sensitive);
    if (!trie) {
        fclose(file);
        return NULL;
    }

    char word[MAX_WORD_LENGTH];
    while (fgets(word, sizeof(word), file)) {
        // 개행 문자 제거
        word[strcspn(word, "\n")] = '\0';

        if (strlen(word) > 0) {
            trie_insert(trie, word, NULL);
        }
    }

    fclose(file);
    return trie;
}

// 자동완성 (빈도순 정렬)
TrieSearchResult* trie_autocomplete(Trie* trie, const char* prefix, size_t max_suggestions) {
    if (!trie || !prefix) return NULL;

    TrieSearchResult* all_results = trie_prefix_search(trie, prefix);
    if (!all_results || all_results->count == 0) {
        return all_results;
    }

    // 최대 제안 수만큼 제한
    if (max_suggestions > 0 && all_results->count > max_suggestions) {
        // 나머지 메모리 해제
        for (size_t i = max_suggestions; i < all_results->count; i++) {
            free(all_results->words[i]);
        }
        all_results->count = max_suggestions;
    }

    return all_results;
}

// 편집 거리 계산 (Levenshtein Distance)
static int calculate_edit_distance(const char* str1, const char* str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);

    int dp[len1 + 1][len2 + 1];

    for (int i = 0; i <= len1; i++) {
        dp[i][0] = i;
    }

    for (int j = 0; j <= len2; j++) {
        dp[0][j] = j;
    }

    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            if (str1[i-1] == str2[j-1]) {
                dp[i][j] = dp[i-1][j-1];
            } else {
                dp[i][j] = 1 + (dp[i-1][j] < dp[i][j-1] ?
                              (dp[i-1][j] < dp[i-1][j-1] ? dp[i-1][j] : dp[i-1][j-1]) :
                              (dp[i][j-1] < dp[i-1][j-1] ? dp[i][j-1] : dp[i-1][j-1]));
            }
        }
    }

    return dp[len1][len2];
}

// 퍼지 검색 (유사한 단어 찾기)
TrieSearchResult* trie_fuzzy_search(Trie* trie, const char* word, int max_distance) {
    if (!trie || !word || max_distance < 0) return NULL;

    TrieSearchResult* all_words = trie_get_all_words(trie);
    if (!all_words) return NULL;

    TrieSearchResult* fuzzy_result = (TrieSearchResult*)calloc(1, sizeof(TrieSearchResult));
    if (!fuzzy_result) {
        trie_free_search_result(all_words);
        return NULL;
    }

    for (size_t i = 0; i < all_words->count; i++) {
        int distance = calculate_edit_distance(word, all_words->words[i]);
        if (distance <= max_distance) {
            add_word_to_result(fuzzy_result, all_words->words[i]);
        }
    }

    trie_free_search_result(all_words);
    return fuzzy_result;
}