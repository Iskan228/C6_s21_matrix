SHELL = /bin/sh
CC = gcc
CCFULL = $(CC) -Wall -Werror -Wextra -std=c11
OS = -lcheck
UNAME = $(shell uname -s)
GCOV_FLAGS = -L. --coverage
TEST_DIR = tests
REPORT_DIR = report
GCOV = gcov
TARGET = s21_matrix.a

ifeq ($(UNAME), Linux)
	OS=-lcheck -lm -lsubunit
endif

SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)
TEST_SRCS = $(wildcard $(TEST_DIR)/*.c)
TEST_OBJS = $(TEST_SRCS:.c=.o)

S21_TEST = $(TEST_DIR)/s21_test
SRC_TEST = $(TEST_DIR)/*.c

all: $(TARGET)

%.o: %.c
	$(CCFULL) -c $< -o $@ $(OS)

$(TEST_DIR)/%.o: $(TEST_DIR)/%.c
	$(CCFULL) -c $< -o $@ $(OS) -I.

$(TARGET): $(OBJS)
	ar rcs $@ $(OBJS)

test: $(TARGET) $(TEST_OBJS)
	$(CCFULL) $(TEST_OBJS) -o $(S21_TEST) $(TARGET) $(OS)
	./$(S21_TEST)

clean:
	rm -rf *.o $(TARGET) $(S21_TEST) $(TEST_DIR)/*.o a.out *.gc* *.info $(REPORT_DIR)

c:
	clang-format --style=Google -i *.c *.h $(TEST_DIR)/*.c

gcov_report: test
	$(CCFULL) -I. $(SRCS) $(TEST_SRCS) $(TARGET) $(OS) $(GCOV_FLAGS) -g
	./a.out
	lcov -t a.out -o test.info -c -d .
	genhtml -o $(REPORT_DIR) test.info
	open $(REPORT_DIR)/index.html

.PHONY: all clean test gcov_report c
