CFLAGS_CORE := -O2 -g -std=gnu11 -Wall -Wextra -Werror -Wno-unused-parameter -I.
SANITIZE := -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer
CFLAGS := $(CFLAGS_CORE) $(SANITIZE)

BIN := build/$(notdir $(patsubst %/,%,$(example)))
SO_SRCS := $(filter-out %_test.c %_bench.c,$(wildcard so/*/*.c))

.PHONY: fmt
fmt:
	@clang-format -i $(example)/*.[ch]

.PHONY: build
build: fmt
	@mkdir -p build
	@cc $(CFLAGS) -o $(BIN) $(example)/main.c $(SO_SRCS) $(libs)

.PHONY: run
run: build
	@$(BIN) $(args) && rm -rf $(BIN) $(BIN).dSYM
