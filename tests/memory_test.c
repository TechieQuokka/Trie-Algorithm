#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/trie.h"

// 간단한 메모리 누수 테스트 (Windows/MinGW 환경용)
static int malloc_count = 0;
static int free_count = 0;

// malloc 래퍼 (디버깅용)
void* debug_malloc(size_t size) {
    malloc_count++;
    void* ptr = malloc(size);
    printf("[MALLOC] %p (%zu bytes) - Count: %d\n", ptr, size, malloc_count);
    return ptr;
}

// free 래퍼 (디버깅용)
void debug_free(void* ptr) {
    if (ptr) {
        free_count++;
        printf("[FREE] %p - Count: %d\n", ptr, free_count);
        free(ptr);
    }
}

void test_basic_memory_management(void) {
    printf("=== Basic Memory Management Test ===\n");

    malloc_count = 0;
    free_count = 0;

    Trie* trie = trie_create(true);
    if (!trie) {
        printf("Failed to create trie\n");
        return;
    }

    printf("Initial state: malloc=%d, free=%d\n", malloc_count, free_count);

    // 단어들 삽입
    const char* words[] = {"hello", "world", "test", "example", "memory"};
    int word_count = sizeof(words) / sizeof(words[0]);

    for (int i = 0; i < word_count; i++) {
        trie_insert(trie, words[i], "value");
    }

    printf("After insertion: malloc=%d, free=%d\n", malloc_count, free_count);

    // 검색 테스트
    for (int i = 0; i < word_count; i++) {
        if (!trie_search(trie, words[i])) {
            printf("Error: word '%s' not found\n", words[i]);
        }
    }

    // 접두사 검색 테스트
    TrieSearchResult* result = trie_prefix_search(trie, "te");
    if (result) {
        printf("Prefix search results: %zu words\n", result->count);
        trie_free_search_result(result);
    }

    printf("After prefix search: malloc=%d, free=%d\n", malloc_count, free_count);

    // Trie 소멸
    trie_destroy(trie);

    printf("After destruction: malloc=%d, free=%d\n", malloc_count, free_count);
    printf("Memory balance: %s\n",
           (malloc_count == free_count) ? "BALANCED" : "IMBALANCED");
}

void test_large_data_memory(void) {
    printf("\n=== Large Data Memory Test ===\n");

    Trie* trie = trie_create(false);
    if (!trie) {
        printf("Failed to create trie\n");
        return;
    }

    // 대량 데이터 삽입
    const int large_count = 1000;
    char word[32];

    printf("Inserting %d words...\n", large_count);
    for (int i = 0; i < large_count; i++) {
        sprintf(word, "word_%d", i);
        trie_insert(trie, word, NULL);
    }

    // 통계 출력
    printf("Word count: %zu\n", trie_get_word_count(trie));
    printf("Node count: %zu\n", trie_get_node_count(trie));
    printf("Estimated memory: %zu bytes\n",
           trie_get_node_count(trie) * sizeof(TrieNode));

    // 일부 검색 테스트
    int found = 0;
    for (int i = 0; i < 100; i++) {
        sprintf(word, "word_%d", i);
        if (trie_search(trie, word)) {
            found++;
        }
    }
    printf("Search test: %d/100 words found\n", found);

    // 접두사 검색
    TrieSearchResult* result = trie_prefix_search(trie, "word_1");
    if (result) {
        printf("Prefix 'word_1' matches: %zu words\n", result->count);
        trie_free_search_result(result);
    }

    trie_destroy(trie);
    printf("Large data test completed\n");
}

void test_file_io_memory(void) {
    printf("\n=== File I/O Memory Test ===\n");

    Trie* trie1 = trie_create(true);
    if (!trie1) {
        printf("Failed to create trie1\n");
        return;
    }

    // 데이터 준비 및 저장
    const char* test_words[] = {
        "file", "input", "output", "memory", "test", "save", "load"
    };
    int count = sizeof(test_words) / sizeof(test_words[0]);

    for (int i = 0; i < count; i++) {
        trie_insert(trie1, test_words[i], "test_value");
    }

    if (trie_save_to_file(trie1, "memory_test.txt") == TRIE_SUCCESS) {
        printf("File saved successfully\n");
    } else {
        printf("File save failed\n");
    }

    trie_destroy(trie1);

    // 파일에서 로드
    Trie* trie2 = trie_load_from_file("memory_test.txt", true);
    if (trie2) {
        printf("File loaded successfully\n");
        printf("Loaded words: %zu\n", trie_get_word_count(trie2));

        // 검증
        int verified = 0;
        for (int i = 0; i < count; i++) {
            if (trie_search(trie2, test_words[i])) {
                verified++;
            }
        }
        printf("Verified words: %d/%d\n", verified, count);

        trie_destroy(trie2);
    } else {
        printf("File load failed\n");
    }

    // 정리
    remove("memory_test.txt");
    printf("File I/O test completed\n");
}

int main(void) {
    printf("Trie Memory Management Test\n");
    printf("===========================\n");

    test_basic_memory_management();
    test_large_data_memory();
    test_file_io_memory();

    printf("\n=== Memory Test Summary ===\n");
    printf("All memory tests completed.\n");
    printf("Note: For detailed memory leak detection, use Valgrind on Linux/macOS\n");

    return 0;
}