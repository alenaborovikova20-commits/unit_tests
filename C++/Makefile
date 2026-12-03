.DEFAULT_GOAL := run
CXX = g++
FLAGS = -std=c++17 -Wall -Wextra -Wpedantic
SOURCES = $(filter-out src/main.cpp,$(wildcard src/*.cpp))
CATCH_LIBS = $(shell pkg-config --libs catch2-with-main 2>/dev/null)
CATCH_FLAGS = $(shell pkg-config --cflags catch2-with-main 2>/dev/null)
.PHONY: run all test test_boost test_google test_catch benchmark coverage lint clean
all:
	$(CXX) $(FLAGS) $(SOURCES) src/main.cpp -o lab3

run: all
	@echo "========== DEMONSTRATION =========="
	./lab3
	$(MAKE) test_boost
	$(MAKE) test_google
	$(MAKE) test_catch
	$(MAKE) benchmark
	$(MAKE) coverage
	$(MAKE) lint

test_boost:
	$(CXX) $(FLAGS) $(SOURCES) tests/boost_test.cpp -o boost_tests
	./boost_tests --log_level=all --report_level=detailed
test_google:
	$(CXX) $(FLAGS) $(SOURCES) tests/google_test.cpp -o google_tests -lgtest_main -lgtest -pthread
	./google_tests --gtest_color=yes
test_catch:
	$(CXX) $(FLAGS) $(CATCH_FLAGS) $(SOURCES) tests/catch_test.cpp -o catch_tests $(CATCH_LIBS)
	./catch_tests --success --durations yes
test: test_boost test_google test_catch
benchmark:
	$(CXX) $(FLAGS) -O2 $(SOURCES) benchmarks/benchmark.cpp -o benchmark
	./benchmark
coverage:
	rm -rf coverage
	mkdir -p coverage
	$(CXX) $(FLAGS) --coverage -O0 $(SOURCES) tests/boost_test.cpp -o coverage/boost_tests
	$(CXX) $(FLAGS) --coverage -O0 $(SOURCES) tests/google_test.cpp -o coverage/google_tests -lgtest_main -lgtest -pthread
	$(CXX) $(FLAGS) --coverage -O0 $(CATCH_FLAGS) $(SOURCES) tests/catch_test.cpp -o coverage/catch_tests $(CATCH_LIBS)
	./coverage/boost_tests --report_level=detailed
	./coverage/google_tests
	./coverage/catch_tests
	lcov --capture --directory coverage \
		--ignore-errors inconsistent,inconsistent \
		--rc geninfo_unexecuted_blocks=1 \
		--include "*/src/*" \
		--include "*/headers/*" \
		--output-file coverage/project.info
	genhtml coverage/project.info --output-directory coverage
	lcov --summary coverage/project.info
	@echo "HTML report: coverage/index.html"
	xdg-open coverage/index.html
lint:
	clang-tidy $(SOURCES) src/main.cpp tests/boost_test.cpp tests/google_test.cpp tests/catch_test.cpp benchmarks/benchmark.cpp -- $(FLAGS) $(CATCH_FLAGS)
clean:
	rm -rf lab3 boost_tests google_tests catch_tests benchmark coverage *.o *.bin
