# Trie Algorithm Makefile
# C언어 Trie 구현을 위한 빌드 시스템

# 컴파일러 및 플래그 설정
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -pedantic -O2
DEBUG_FLAGS = -g -DDEBUG -O0
INCLUDE_DIR = include
SRC_DIR = src
TEST_DIR = tests
EXAMPLE_DIR = examples
BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj

# 소스 파일
SOURCES = $(SRC_DIR)/trie.c
OBJECTS = $(OBJ_DIR)/trie.o
HEADERS = $(INCLUDE_DIR)/trie.h

# 실행 파일
TEST_EXEC = $(BUILD_DIR)/test_trie
DEMO_EXEC = $(BUILD_DIR)/demo
LIB_STATIC = $(BUILD_DIR)/libtrie.a
LIB_SHARED = $(BUILD_DIR)/libtrie.so

# 기본 타겟
.PHONY: all clean test demo install debug help

all: $(LIB_STATIC) $(LIB_SHARED) $(TEST_EXEC) $(DEMO_EXEC)

# 디렉토리 생성
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# 오브젝트 파일 컴파일
$(OBJ_DIR)/trie.o: $(SRC_DIR)/trie.c $(HEADERS) | $(OBJ_DIR)
	$(CC) $(CFLAGS) -fPIC -I$(INCLUDE_DIR) -c $< -o $@

# 정적 라이브러리 생성
$(LIB_STATIC): $(OBJECTS) | $(BUILD_DIR)
	ar rcs $@ $^

# 동적 라이브러리 생성
$(LIB_SHARED): $(OBJECTS) | $(BUILD_DIR)
	$(CC) -shared -o $@ $^

# 테스트 프로그램 빌드
$(TEST_EXEC): $(TEST_DIR)/test_trie.c $(LIB_STATIC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) $< -L$(BUILD_DIR) -ltrie -o $@

# 데모 프로그램 빌드
$(DEMO_EXEC): $(EXAMPLE_DIR)/demo.c $(LIB_STATIC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) $< -L$(BUILD_DIR) -ltrie -o $@

# 디버그 빌드
debug: CFLAGS += $(DEBUG_FLAGS)
debug: all

# 테스트 실행
test: $(TEST_EXEC)
	@echo "Running Trie Algorithm Tests..."
	@$(TEST_EXEC)

# 데모 실행
demo: $(DEMO_EXEC)
	@echo "Running Trie Algorithm Demo..."
	@$(DEMO_EXEC)

# 메모리 누수 검사 (Valgrind가 설치된 경우)
memcheck: $(TEST_EXEC)
	@if command -v valgrind >/dev/null 2>&1; then \
		echo "Running memory leak check..."; \
		valgrind --leak-check=full --show-leak-kinds=all $(TEST_EXEC); \
	else \
		echo "Valgrind not found. Running test without memory check."; \
		$(TEST_EXEC); \
	fi

# 정적 분석 (cppcheck가 설치된 경우)
analyze:
	@if command -v cppcheck >/dev/null 2>&1; then \
		echo "Running static analysis..."; \
		cppcheck --enable=all --std=c99 $(SRC_DIR)/ $(INCLUDE_DIR)/; \
	else \
		echo "cppcheck not found. Skipping static analysis."; \
	fi

# 코드 포맷팅 (clang-format이 설치된 경우)
format:
	@if command -v clang-format >/dev/null 2>&1; then \
		echo "Formatting code..."; \
		find $(SRC_DIR) $(INCLUDE_DIR) $(TEST_DIR) $(EXAMPLE_DIR) -name "*.c" -o -name "*.h" | xargs clang-format -i; \
		echo "Code formatting completed."; \
	else \
		echo "clang-format not found. Skipping code formatting."; \
	fi

# 벤치마크 실행
benchmark: $(TEST_EXEC)
	@echo "Running performance benchmark..."
	@echo "Note: Performance test is included in the test suite"
	@$(TEST_EXEC) | grep -E "(Performance|words/sec|seconds)"

# 설치 (Unix 계열 시스템용)
install: $(LIB_STATIC) $(LIB_SHARED) $(HEADERS)
	@echo "Installing Trie library..."
	@if [ "$(shell uname)" != "MINGW64_NT"* ]; then \
		sudo cp $(LIB_STATIC) /usr/local/lib/; \
		sudo cp $(LIB_SHARED) /usr/local/lib/; \
		sudo cp $(HEADERS) /usr/local/include/; \
		sudo ldconfig; \
		echo "Installation completed."; \
	else \
		echo "Windows installation not implemented. Use manual installation."; \
	fi

# 문서 생성 (Doxygen이 설치된 경우)
docs:
	@if command -v doxygen >/dev/null 2>&1; then \
		echo "Generating documentation..."; \
		doxygen Doxyfile 2>/dev/null || echo "Doxyfile not found. Creating basic documentation..."; \
		mkdir -p docs/html; \
		echo "Documentation placeholder created in docs/html/"; \
	else \
		echo "Doxygen not found. Documentation generation skipped."; \
	fi

# 커버리지 테스트 (gcov 지원)
coverage: CFLAGS += --coverage
coverage: $(TEST_EXEC)
	@echo "Running coverage analysis..."
	@$(TEST_EXEC)
	@if command -v gcov >/dev/null 2>&1; then \
		gcov $(SRC_DIR)/trie.c; \
		echo "Coverage report generated."; \
	else \
		echo "gcov not found. Coverage analysis skipped."; \
	fi

# 정리
clean:
	@echo "Cleaning build files..."
	@rm -rf $(BUILD_DIR)
	@rm -f *.gcov *.gcda *.gcno
	@echo "Clean completed."

# 전체 정리 (생성된 모든 파일 삭제)
distclean: clean
	@rm -rf docs/html
	@rm -f sample_dict.txt test_trie.txt

# 도움말
help:
	@echo "Trie Algorithm Makefile"
	@echo "======================="
	@echo ""
	@echo "Available targets:"
	@echo "  all       - Build all targets (libraries, test, demo)"
	@echo "  test      - Build and run tests"
	@echo "  demo      - Build and run demo"
	@echo "  debug     - Build with debug flags"
	@echo "  memcheck  - Run tests with memory leak detection"
	@echo "  analyze   - Run static code analysis"
	@echo "  format    - Format source code"
	@echo "  benchmark - Run performance benchmark"
	@echo "  coverage  - Run coverage analysis"
	@echo "  install   - Install library system-wide (Unix)"
	@echo "  docs      - Generate documentation"
	@echo "  clean     - Remove build files"
	@echo "  distclean - Remove all generated files"
	@echo "  help      - Show this help message"
	@echo ""
	@echo "Examples:"
	@echo "  make test       # Build and run tests"
	@echo "  make debug test # Build with debug info and run tests"
	@echo "  make clean all  # Clean and rebuild everything"

# 의존성 규칙
$(OBJECTS): $(HEADERS)

# Windows 호환성을 위한 추가 타겟
.PHONY: windows-test windows-demo

windows-test: $(BUILD_DIR)/test_trie.exe

windows-demo: $(BUILD_DIR)/demo.exe

$(BUILD_DIR)/test_trie.exe: $(TEST_DIR)/test_trie.c $(LIB_STATIC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) $< -L$(BUILD_DIR) -ltrie -o $@

$(BUILD_DIR)/demo.exe: $(EXAMPLE_DIR)/demo.c $(LIB_STATIC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) $< -L$(BUILD_DIR) -ltrie -o $@