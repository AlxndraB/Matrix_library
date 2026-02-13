CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -I.
LINK_FLAGS = --coverage
GCOV_FLAGS = -fprofile-arcs -ftest-coverage

SRC = s21_calc_complements.c s21_create_matrix.c s21_determinant.c s21_eq_matrix.c s21_inverse_matrix.c s21_mult_matrix.c s21_mult_number_matrix.c s21_helper.c s21_remove_matrix.c s21_sub_matrix.c s21_sum_matrix.c s21_transpose.c 
SRC_TEST = tests/main_tests.c

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S), Linux)
	CFLAGS += -D__linux__
    TEST_LIBS = -lcheck_pic -lrt -lm -lpthread -lsubunit
    COVERAGE_LIBS = -lgcov
else ifeq ($(UNAME_S), Darwin)
    CFLAGS += -D__APPLE__
    TEST_LIBS = -lcheck -lm -lpthread
    COVERAGE_LIBS =
endif

OBJ = $(SRC:.c=.o)
OBJ_COV = $(SRC:.c=.cov.o)
OBJ_TEST_COV = $(SRC_TEST:.c=.cov.o)

.PHONY: all test gcov_report clean rebuild clang_check clang_fix valgrind


all: clean s21_matrix.a test gcov_report

s21_matrix.a: $(OBJ)
	ar rcs $@ $^
	ranlib $@

s21_matrix_cov.a: $(OBJ_COV)
	ar rcs $@ $^
	ranlib $@

%.o: %.c s21_matrix.h
	$(CC) $(CFLAGS) -c $< -o $@

%.cov.o: %.c s21_matrix.h
	$(CC) $(CFLAGS) $(GCOV_FLAGS) -c $< -o $@

tests/%.o: tests/%.c s21_matrix.h
	$(CC) $(CFLAGS) -c $< -o $@

tests/%.cov.o: tests/%.c s21_matrix.h
	$(CC) $(CFLAGS) $(GCOV_FLAGS) -c $< -o $@

checkmk:
	rm -rf tests/main_tests.check;
	rm -rf $(SRC_TEST);
	@for f in tests/test_*.check; do (cat "$${f}"; echo) >> tests/main_tests.check; done
	checkmk tests/main_tests.check > $(SRC_TEST)
	clang-format -i $(SRC_TEST)

test: checkmk s21_matrix.a
	$(CC) $(CFLAGS) -c ./tests/main_tests.c -o ./tests/main_tests.o
	$(CC) $(CFLAGS) tests/main_tests.o s21_matrix.a -o test $(TEST_LIBS)
	rm -rf tests/main_tests.o;
	./test

gcov_report: checkmk s21_matrix.a
	mkdir -p logs
	$(CC) $(CFLAGS) -fprofile-arcs -ftest-coverage s21_matrix.a $(SRC_TEST) $(SRC) -o logs/gcov_report $(CLIBS) $(TEST_LIBS)
	./logs/gcov_report
	gcovr --html-details --exclude '$(SRC_TEST)' --exclude 'tests/test_.*\.check' -o logs/index.html
	xdg-open logs/index.html || open logs/index.html

lcov_report: checkmk s21_matrix.a
	mkdir -p logs_lcov
	$(CC) $(CFLAGS) -fprofile-arcs -ftest-coverage s21_matrix.a $(SRC_TEST) $(SRC) -o logs_lcov/gcov_test $(CLIBS) $(TEST_LIBS)
	./logs_lcov/gcov_test
	lcov -t "Tests coverage" -o logs_lcov/gcov_test.info -c -d .
	lcov --remove logs_lcov/gcov_test.info '*/tests/*' -o logs_lcov/gcov_test.info.filtered
	genhtml -o report logs_lcov/gcov_test.info.filtered
	xdg-open report/index.html || open report/index.html
	rm -f ./functions/*.cov.* ./tests/*.cov.* ./*.*cov.* *cov.a *.info
	@echo "Отчёт gcov создан: report/index.html"

clean:
	rm -f *.o *.a *.gcda *.gcno *.gcov tests/*.o test tests/*.gcda tests/*.gcno tests/*.gcov
	rm -rf report logs_lcov logs
	@echo "ОЧИСТКА УСПЕШНА ЗАВЕРШЕНА"

rebuild: clean all

clang_check:
	clang-format -n *.c *.h */*.c */*.h

clang_fix:
	clang-format -i *.c *.h */*.c */*.h

valgrind: test
	valgrind --trace-children=yes --track-origins=yes --track-fds=yes \
	         --tool=memcheck --leak-check=full --show-leak-kinds=all \
	         --log-file="./report.log" ./test

cpp:
	cppcheck --enable=all $(SRC) --suppress=unusedFunction --suppress=missingIncludeSystem