# Compiler and flags
OS := $(shell uname)
CC := gcc

CFLAGS = -Wall -Wextra -Werror -std=c11
GCOVFLAGS := -fprofile-arcs -ftest-coverage
LDFLAGS := -lcheck -lm -lpthread -lsubunit
LIB_NAME := s21_matrix.a

SRC_DIR := core
TEST_DIR := tests
COV_DIR := coverage

LIB_SOURCES := $(wildcard $(SRC_DIR)/*.c)
LIB_OBJECTS := $(LIB_SOURCES:.c=.o)

TEST_SOURCES := $(wildcard $(TEST_DIR)/*.c)
TEST_OBJECTS := $(TEST_SOURCES:.c=.o)

ifeq ($(OS), Darwin)
    CFLAGS += -I/opt/homebrew/include
    LDFLAGS += -L/opt/homebrew/lib
endif

.PHONY: all clean test $(LIB_NAME) gcov_report cf-format cf-check memcheck open rebuild

all: $(LIB_NAME)

$(LIB_NAME): $(LIB_OBJECTS)
	ar rcs $@ $^
	ranlib $@
	@rm -f $(LIB_OBJECTS)  # Удаление объектных файлов библиотеки после сборки

# Исправлено: Правильная компиляция исходников библиотеки
$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

test: $(TEST_OBJECTS) $(LIB_NAME)
	$(CC) $(CFLAGS) $(TEST_OBJECTS) -L. -l:$(LIB_NAME) -o s21_tests $(LDFLAGS)
	@rm -f $(TEST_OBJECTS)  # Удаление объектных файлов тестов после сборки
	./s21_tests | grep -v "Running suite(s):"

# Исправлено: Компиляция каждого тестового файла отдельно
$(TEST_DIR)/%.o: $(TEST_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

gcov_report: CFLAGS += $(GCOVFLAGS)
gcov_report: test
	./s21_tests
	@mkdir -p $(COV_DIR)
	lcov --capture --directory . --output-file $(COV_DIR)/coverage.info --ignore-errors source \
	&& lcov --remove $(COV_DIR)/coverage.info '*/tests/*' --output-file $(COV_DIR)/coverage.info
	genhtml $(COV_DIR)/coverage.info --output-directory $(COV_DIR)/html
	rm core/*.gcno core/*.gcda tests/*.gcno tests/*.gcda 

cf-format:
	find . -type f -name "*.c" -o -name "*.h" | xargs clang-format -i
	
cf-check:    
	find . -type f -name "*.c" -o -name "*.h" | xargs clang-format --dry-run --Werror

memcheck: test
ifeq ($(OS), Darwin)
	leaks -atExit -- ./s21_tests
else
	valgrind --tool=memcheck --leak-check=yes ./s21_tests
endif

clean:
	rm -rf $(LIB_OBJECTS) $(TEST_OBJECTS) s21_tests $(LIB_NAME) *.gcda *.gcno *.info
	rm -rf coverage
	rm -rf core/*.gcno core/*.gcda tests/*.gcno tests/*.gcda 

rebuild: clean all