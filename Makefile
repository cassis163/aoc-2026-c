CC = gcc
CFLAGS = -Wall -Wextra -lm
BIN = bin

EXERCISES = $(patsubst src/%/main.c,$(BIN)/%,$(wildcard src/*/main.c))
TEST_SRCS = $(wildcard tests/*/test_*.c)
TESTS = $(addprefix $(BIN)/, $(notdir $(basename $(TEST_SRCS))))

.PHONY: all test clean run-% valgrind FORCE

all: $(EXERCISES)

test: $(TESTS)
	@for t in $(TESTS); do echo "Running $$t..."; ./$$t; done

VALGRIND_FLAGS = --leak-check=full --show-leak-kinds=all --track-origins=yes -s

valgrind: $(TESTS)
	@for t in $(TESTS); do echo "Valgrinding $$t..."; valgrind $(VALGRIND_FLAGS) ./$$t; done

$(BIN)/test_%: FORCE
	mkdir -p $(BIN)
	$(CC) $(CFLAGS) -o $@ $(wildcard tests/*/$(@F).c) -lcunit

$(BIN)/%: src/%/main.c
	mkdir -p $(BIN)
	$(CC) $(CFLAGS) -o $@ $<

run-%: $(BIN)/%
	cd src/$* && ../../$(BIN)/$*

FORCE:

clean:
	rm -rf $(BIN)
