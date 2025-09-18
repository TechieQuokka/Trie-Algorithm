#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/trie.h"

void demo_basic_usage(void) {
    printf("=== Basic Trie Usage Demo ===\n\n");

    // Trie 생성
    Trie* trie = trie_create(true);  // case sensitive
    if (!trie) {
        printf("Failed to create trie\n");
        return;
    }

    // 단어 삽입
    printf("1. Inserting words with values...\n");
    trie_insert(trie, "apple", "A red or green fruit");
    trie_insert(trie, "application", "A computer program");
    trie_insert(trie, "apply", "To put to use");
    trie_insert(trie, "banana", "A yellow fruit");
    trie_insert(trie, "band", "A musical group");
    trie_insert(trie, "bandana", "A colorful cloth");

    // 통계 출력
    trie_print_statistics(trie);

    // 검색 테스트
    printf("\n2. Searching for words...\n");
    const char* search_words[] = {"apple", "app", "application", "xyz"};
    int num_search = sizeof(search_words) / sizeof(search_words[0]);

    for (int i = 0; i < num_search; i++) {
        bool found = trie_search(trie, search_words[i]);
        printf("'%s': %s", search_words[i], found ? "FOUND" : "NOT FOUND");

        if (found) {
            const char* value = trie_get_value(trie, search_words[i]);
            if (value) {
                printf(" - %s", value);
            }
        }
        printf("\n");
    }

    trie_destroy(trie);
    printf("\n");
}

void demo_autocomplete(void) {
    printf("=== Autocomplete Demo ===\n\n");

    Trie* trie = trie_create(false);  // case insensitive

    // 프로그래밍 관련 단어들 삽입
    printf("1. Adding programming-related words...\n");
    const char* prog_words[] = {
        "program", "programming", "programmer", "progress", "project",
        "function", "functional", "variable", "algorithm", "structure",
        "computer", "compile", "code", "coding", "class", "object"
    };

    int num_words = sizeof(prog_words) / sizeof(prog_words[0]);
    for (int i = 0; i < num_words; i++) {
        trie_insert(trie, prog_words[i], NULL);
    }

    printf("Added %d words to the trie.\n\n", num_words);

    // 자동완성 데모
    printf("2. Autocomplete demonstrations:\n");
    const char* prefixes[] = {"prog", "fun", "com", "c"};
    int num_prefixes = sizeof(prefixes) / sizeof(prefixes[0]);

    for (int i = 0; i < num_prefixes; i++) {
        printf("\nAutocomplete for '%s':\n", prefixes[i]);

        TrieSearchResult* result = trie_autocomplete(trie, prefixes[i], 5);
        if (result && result->count > 0) {
            for (size_t j = 0; j < result->count; j++) {
                printf("  %zu. %s\n", j + 1, result->words[j]);
            }
        } else {
            printf("  No suggestions found.\n");
        }

        if (result) {
            trie_free_search_result(result);
        }
    }

    trie_destroy(trie);
    printf("\n");
}

void demo_fuzzy_search(void) {
    printf("=== Fuzzy Search Demo ===\n\n");

    Trie* trie = trie_create(true);

    // 동물 이름들 삽입
    printf("1. Adding animal names...\n");
    const char* animals[] = {
        "cat", "dog", "rat", "bat", "cow", "pig", "fox", "owl",
        "bear", "deer", "lion", "tiger", "elephant", "giraffe"
    };

    int num_animals = sizeof(animals) / sizeof(animals[0]);
    for (int i = 0; i < num_animals; i++) {
        trie_insert(trie, animals[i], NULL);
    }

    printf("Added %d animal names.\n\n", num_animals);

    // 퍼지 검색 데모
    printf("2. Fuzzy search demonstrations:\n");
    const char* search_terms[] = {"cat", "brd", "elefant"};
    int distances[] = {1, 2, 2};
    int num_searches = sizeof(search_terms) / sizeof(search_terms[0]);

    for (int i = 0; i < num_searches; i++) {
        printf("\nFuzzy search for '%s' (max distance %d):\n",
               search_terms[i], distances[i]);

        TrieSearchResult* result = trie_fuzzy_search(trie, search_terms[i], distances[i]);
        if (result && result->count > 0) {
            for (size_t j = 0; j < result->count; j++) {
                printf("  - %s\n", result->words[j]);
            }
        } else {
            printf("  No similar words found.\n");
        }

        if (result) {
            trie_free_search_result(result);
        }
    }

    trie_destroy(trie);
    printf("\n");
}

void demo_file_operations(void) {
    printf("=== File Operations Demo ===\n\n");

    Trie* trie = trie_create(true);

    // 데이터 준비
    printf("1. Creating sample dictionary...\n");
    const char* dictionary[] = {
        "hello", "world", "computer", "science", "algorithm",
        "data", "structure", "programming", "language", "memory"
    };

    int num_dict = sizeof(dictionary) / sizeof(dictionary[0]);
    for (int i = 0; i < num_dict; i++) {
        trie_insert(trie, dictionary[i], NULL);
    }

    printf("Created dictionary with %d words.\n", num_dict);

    // 파일에 저장
    printf("\n2. Saving to file 'sample_dict.txt'...\n");
    TrieResult save_result = trie_save_to_file(trie, "sample_dict.txt");
    if (save_result == TRIE_SUCCESS) {
        printf("Dictionary saved successfully!\n");
    } else {
        printf("Failed to save dictionary.\n");
        trie_destroy(trie);
        return;
    }

    // 원본 Trie 삭제
    trie_destroy(trie);

    // 파일에서 로드
    printf("\n3. Loading from file...\n");
    Trie* loaded_trie = trie_load_from_file("sample_dict.txt", true);
    if (loaded_trie) {
        printf("Dictionary loaded successfully!\n");
        trie_print_statistics(loaded_trie);

        // 검증
        printf("\n4. Verifying loaded data:\n");
        for (int i = 0; i < 3; i++) {  // 처음 3개만 확인
            bool found = trie_search(loaded_trie, dictionary[i]);
            printf("'%s': %s\n", dictionary[i], found ? "✓" : "✗");
        }

        trie_destroy(loaded_trie);
    } else {
        printf("Failed to load dictionary from file.\n");
    }

    // 정리
    remove("sample_dict.txt");
    printf("\nTemporary file cleaned up.\n\n");
}

void demo_interactive_search(void) {
    printf("=== Interactive Search Demo ===\n\n");

    Trie* trie = trie_create(false);  // case insensitive

    // 샘플 데이터 로드
    printf("Loading sample words...\n");
    const char* words[] = {
        "hello", "help", "hero", "helicopter", "heart", "heat",
        "world", "word", "work", "worry", "worst", "worth",
        "computer", "compute", "company", "compare", "complete"
    };

    int num_words = sizeof(words) / sizeof(words[0]);
    for (int i = 0; i < num_words; i++) {
        trie_insert(trie, words[i], NULL);
    }

    printf("Loaded %d words for demonstration.\n\n", num_words);

    // 시뮬레이션된 대화형 검색
    printf("Simulated interactive search:\n");
    printf("(In a real application, this would accept user input)\n\n");

    const char* user_inputs[] = {"h", "he", "hel", "w", "wo", "com"};
    int num_inputs = sizeof(user_inputs) / sizeof(user_inputs[0]);

    for (int i = 0; i < num_inputs; i++) {
        printf("User types: '%s'\n", user_inputs[i]);
        printf("Suggestions:\n");

        TrieSearchResult* result = trie_autocomplete(trie, user_inputs[i], 3);
        if (result && result->count > 0) {
            for (size_t j = 0; j < result->count; j++) {
                printf("  %zu. %s\n", j + 1, result->words[j]);
            }
        } else {
            printf("  (no suggestions)\n");
        }

        if (result) {
            trie_free_search_result(result);
        }

        printf("\n");
    }

    trie_destroy(trie);
}

int main(void) {
    printf("Trie Algorithm Demonstration\n");
    printf("============================\n\n");

    demo_basic_usage();
    demo_autocomplete();
    demo_fuzzy_search();
    demo_file_operations();
    demo_interactive_search();

    printf("Demo completed! Check the test program for more comprehensive testing.\n");

    return 0;
}