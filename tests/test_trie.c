#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <time.h>
#include "../include/trie.h"

// 테스트 통계
static int tests_run = 0;
static int tests_passed = 0;

// 테스트 매크로
#define ASSERT_TRUE(expr) \
    do { \
        tests_run++; \
        if (expr) { \
            tests_passed++; \
            printf("✓ PASS: %s\n", #expr); \
        } else { \
            printf("✗ FAIL: %s (line %d)\n", #expr, __LINE__); \
        } \
    } while(0)

#define ASSERT_FALSE(expr) \
    do { \
        tests_run++; \
        if (!(expr)) { \
            tests_passed++; \
            printf("✓ PASS: !(%s)\n", #expr); \
        } else { \
            printf("✗ FAIL: !(%s) (line %d)\n", #expr, __LINE__); \
        } \
    } while(0)

#define ASSERT_EQUAL(a, b) \
    do { \
        tests_run++; \
        if ((a) == (b)) { \
            tests_passed++; \
            printf("✓ PASS: %s == %s\n", #a, #b); \
        } else { \
            printf("✗ FAIL: %s != %s (%d != %d) (line %d)\n", #a, #b, (int)(a), (int)(b), __LINE__); \
        } \
    } while(0)

#define ASSERT_STRING_EQUAL(a, b) \
    do { \
        tests_run++; \
        if (a && b && strcmp(a, b) == 0) { \
            tests_passed++; \
            printf("✓ PASS: %s == %s\n", #a, #b); \
        } else { \
            printf("✗ FAIL: %s != %s (\"%s\" != \"%s\") (line %d)\n", #a, #b, a?a:"NULL", b?b:"NULL", __LINE__); \
        } \
    } while(0)

// 테스트 함수들
void test_trie_creation_and_destruction(void) {
    printf("\n=== Testing Trie Creation and Destruction ===\n");

    Trie* trie = trie_create(true);
    ASSERT_TRUE(trie != NULL);
    ASSERT_EQUAL(trie_get_word_count(trie), 0);
    ASSERT_EQUAL(trie_get_node_count(trie), 1); // root node

    trie_destroy(trie);
    printf("Trie destroyed successfully\n");
}

void test_basic_insertion_and_search(void) {
    printf("\n=== Testing Basic Insertion and Search ===\n");

    Trie* trie = trie_create(true);

    // 기본 삽입 테스트
    ASSERT_EQUAL(trie_insert(trie, "hello", "greeting"), TRIE_SUCCESS);
    ASSERT_EQUAL(trie_insert(trie, "world", "place"), TRIE_SUCCESS);
    ASSERT_EQUAL(trie_insert(trie, "help", "assistance"), TRIE_SUCCESS);

    ASSERT_EQUAL(trie_get_word_count(trie), 3);

    // 검색 테스트
    ASSERT_TRUE(trie_search(trie, "hello"));
    ASSERT_TRUE(trie_search(trie, "world"));
    ASSERT_TRUE(trie_search(trie, "help"));
    ASSERT_FALSE(trie_search(trie, "hell"));
    ASSERT_FALSE(trie_search(trie, "worldly"));
    ASSERT_FALSE(trie_search(trie, "nonexistent"));

    trie_destroy(trie);
}

void test_case_sensitivity(void) {
    printf("\n=== Testing Case Sensitivity ===\n");

    // Case sensitive trie
    Trie* case_sensitive = trie_create(true);
    trie_insert(case_sensitive, "Hello", "greeting1");
    trie_insert(case_sensitive, "hello", "greeting2");

    ASSERT_TRUE(trie_search(case_sensitive, "Hello"));
    ASSERT_TRUE(trie_search(case_sensitive, "hello"));
    ASSERT_FALSE(trie_search(case_sensitive, "HELLO"));

    // Case insensitive trie
    Trie* case_insensitive = trie_create(false);
    trie_insert(case_insensitive, "Hello", "greeting");

    ASSERT_TRUE(trie_search(case_insensitive, "Hello"));
    ASSERT_TRUE(trie_search(case_insensitive, "hello"));
    ASSERT_TRUE(trie_search(case_insensitive, "HELLO"));
    ASSERT_TRUE(trie_search(case_insensitive, "HeLLo"));

    trie_destroy(case_sensitive);
    trie_destroy(case_insensitive);
}

void test_value_storage_and_retrieval(void) {
    printf("\n=== Testing Value Storage and Retrieval ===\n");

    Trie* trie = trie_create(true);

    trie_insert(trie, "apple", "red fruit");
    trie_insert(trie, "banana", "yellow fruit");
    trie_insert(trie, "cherry", "small red fruit");

    ASSERT_STRING_EQUAL(trie_get_value(trie, "apple"), "red fruit");
    ASSERT_STRING_EQUAL(trie_get_value(trie, "banana"), "yellow fruit");
    ASSERT_STRING_EQUAL(trie_get_value(trie, "cherry"), "small red fruit");
    ASSERT_TRUE(trie_get_value(trie, "nonexistent") == NULL);

    trie_destroy(trie);
}

void test_deletion(void) {
    printf("\n=== Testing Deletion ===\n");

    Trie* trie = trie_create(true);

    trie_insert(trie, "test", "value1");
    trie_insert(trie, "testing", "value2");
    trie_insert(trie, "tester", "value3");

    ASSERT_EQUAL(trie_get_word_count(trie), 3);
    ASSERT_TRUE(trie_search(trie, "test"));

    // 삭제 테스트
    ASSERT_EQUAL(trie_delete(trie, "test"), TRIE_SUCCESS);
    ASSERT_EQUAL(trie_get_word_count(trie), 2);
    ASSERT_FALSE(trie_search(trie, "test"));
    ASSERT_TRUE(trie_search(trie, "testing"));
    ASSERT_TRUE(trie_search(trie, "tester"));

    // 존재하지 않는 단어 삭제
    ASSERT_EQUAL(trie_delete(trie, "nonexistent"), TRIE_ERROR_WORD_NOT_FOUND);

    trie_destroy(trie);
}

void test_prefix_search(void) {
    printf("\n=== Testing Prefix Search ===\n");

    Trie* trie = trie_create(true);

    trie_insert(trie, "hello", NULL);
    trie_insert(trie, "help", NULL);
    trie_insert(trie, "hero", NULL);
    trie_insert(trie, "helicopter", NULL);
    trie_insert(trie, "world", NULL);

    TrieSearchResult* result = trie_prefix_search(trie, "he");
    ASSERT_TRUE(result != NULL);
    ASSERT_EQUAL(result->count, 4); // hello, help, hero, helicopter

    printf("Words with prefix 'he':\n");
    for (size_t i = 0; i < result->count; i++) {
        printf("  - %s\n", result->words[i]);
    }

    trie_free_search_result(result);

    // 존재하지 않는 접두사
    result = trie_prefix_search(trie, "xyz");
    ASSERT_TRUE(result != NULL);
    ASSERT_EQUAL(result->count, 0);

    trie_free_search_result(result);
    trie_destroy(trie);
}

void test_autocomplete(void) {
    printf("\n=== Testing Autocomplete ===\n");

    Trie* trie = trie_create(true);

    trie_insert(trie, "program", "computer program");
    trie_insert(trie, "programming", "act of programming");
    trie_insert(trie, "programmer", "person who programs");
    trie_insert(trie, "project", "work project");
    trie_insert(trie, "progress", "forward movement");

    TrieSearchResult* result = trie_autocomplete(trie, "prog", 3);
    ASSERT_TRUE(result != NULL);
    ASSERT_TRUE(result->count <= 3);

    printf("Autocomplete suggestions for 'prog' (max 3):\n");
    for (size_t i = 0; i < result->count; i++) {
        printf("  - %s\n", result->words[i]);
    }

    trie_free_search_result(result);
    trie_destroy(trie);
}

void test_fuzzy_search(void) {
    printf("\n=== Testing Fuzzy Search ===\n");

    Trie* trie = trie_create(true);

    trie_insert(trie, "cat", NULL);
    trie_insert(trie, "bat", NULL);
    trie_insert(trie, "rat", NULL);
    trie_insert(trie, "hat", NULL);
    trie_insert(trie, "car", NULL);
    trie_insert(trie, "card", NULL);

    TrieSearchResult* result = trie_fuzzy_search(trie, "cat", 1);
    ASSERT_TRUE(result != NULL);

    printf("Fuzzy search for 'cat' (max distance 1):\n");
    for (size_t i = 0; i < result->count; i++) {
        printf("  - %s\n", result->words[i]);
    }

    trie_free_search_result(result);
    trie_destroy(trie);
}

void test_file_operations(void) {
    printf("\n=== Testing File Operations ===\n");

    Trie* trie = trie_create(true);

    // 데이터 삽입
    trie_insert(trie, "apple", "fruit");
    trie_insert(trie, "application", "software");
    trie_insert(trie, "apply", "verb");
    trie_insert(trie, "banana", "fruit");

    // 파일에 저장
    TrieResult save_result = trie_save_to_file(trie, "test_trie.txt");
    ASSERT_EQUAL(save_result, TRIE_SUCCESS);

    // 새 Trie에 로드
    Trie* loaded_trie = trie_load_from_file("test_trie.txt", true);
    ASSERT_TRUE(loaded_trie != NULL);
    ASSERT_EQUAL(trie_get_word_count(loaded_trie), trie_get_word_count(trie));

    // 로드된 데이터 검증
    ASSERT_TRUE(trie_search(loaded_trie, "apple"));
    ASSERT_TRUE(trie_search(loaded_trie, "application"));
    ASSERT_TRUE(trie_search(loaded_trie, "apply"));
    ASSERT_TRUE(trie_search(loaded_trie, "banana"));

    trie_destroy(trie);
    trie_destroy(loaded_trie);

    // 테스트 파일 정리
    remove("test_trie.txt");
}

void test_edge_cases(void) {
    printf("\n=== Testing Edge Cases ===\n");

    Trie* trie = trie_create(true);

    // NULL 포인터 테스트
    ASSERT_EQUAL(trie_insert(NULL, "test", NULL), TRIE_ERROR_NULL_POINTER);
    ASSERT_EQUAL(trie_insert(trie, NULL, NULL), TRIE_ERROR_NULL_POINTER);
    ASSERT_FALSE(trie_search(NULL, "test"));
    ASSERT_FALSE(trie_search(trie, NULL));

    // 빈 문자열 테스트
    ASSERT_EQUAL(trie_insert(trie, "", "empty"), TRIE_SUCCESS);
    ASSERT_TRUE(trie_search(trie, ""));

    // 단일 문자 테스트
    ASSERT_EQUAL(trie_insert(trie, "a", "letter a"), TRIE_SUCCESS);
    ASSERT_TRUE(trie_search(trie, "a"));

    // 긴 문자열 테스트
    char long_word[300];
    memset(long_word, 'a', 299);
    long_word[299] = '\0';
    ASSERT_EQUAL(trie_insert(trie, long_word, NULL), TRIE_ERROR_WORD_TOO_LONG);

    trie_destroy(trie);
}

void test_performance(void) {
    printf("\n=== Testing Performance ===\n");

    Trie* trie = trie_create(true);
    clock_t start, end;

    // 대량 삽입 테스트
    const int num_words = 10000;
    char word[20];

    start = clock();
    for (int i = 0; i < num_words; i++) {
        sprintf(word, "word_%d", i);
        trie_insert(trie, word, NULL);
    }
    end = clock();

    double insert_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Inserted %d words in %.3f seconds (%.0f words/sec)\n",
           num_words, insert_time, num_words / insert_time);

    ASSERT_EQUAL(trie_get_word_count(trie), num_words);

    // 대량 검색 테스트
    start = clock();
    int found_count = 0;
    for (int i = 0; i < num_words; i++) {
        sprintf(word, "word_%d", i);
        if (trie_search(trie, word)) {
            found_count++;
        }
    }
    end = clock();

    double search_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Searched %d words in %.3f seconds (%.0f searches/sec)\n",
           num_words, search_time, num_words / search_time);

    ASSERT_EQUAL(found_count, num_words);

    trie_destroy(trie);
}

void print_test_summary(void) {
    printf("\n==================================================\n");
    printf("TEST SUMMARY\n");
    printf("==================================================\n");
    printf("Tests Run: %d\n", tests_run);
    printf("Tests Passed: %d\n", tests_passed);
    printf("Tests Failed: %d\n", tests_run - tests_passed);
    printf("Success Rate: %.1f%%\n", (double)tests_passed / tests_run * 100);
    printf("==================================================\n");

    if (tests_passed == tests_run) {
        printf("🎉 ALL TESTS PASSED! 🎉\n");
    } else {
        printf("❌ SOME TESTS FAILED ❌\n");
    }
}

int main(void) {
    printf("Trie Algorithm Test Suite\n");
    printf("========================\n");

    test_trie_creation_and_destruction();
    test_basic_insertion_and_search();
    test_case_sensitivity();
    test_value_storage_and_retrieval();
    test_deletion();
    test_prefix_search();
    test_autocomplete();
    test_fuzzy_search();
    test_file_operations();
    test_edge_cases();
    test_performance();

    print_test_summary();

    return (tests_passed == tests_run) ? 0 : 1;
}