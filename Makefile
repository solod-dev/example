CFLAGS_CORE := -O2 -g -std=gnu11 -Wall -Wextra -Werror -Wno-unused-parameter -I.
SANITIZE := -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer
CFLAGS := $(CFLAGS_CORE) $(SANITIZE)

.PHONY: fmt
fmt:
	@clang-format -i $(example)/*.[ch]

.PHONY: run
run:
	@mkdir -p build
	@clang-format -i $(example)/*.[ch]
	@cc $(CFLAGS) -I. -o build/main $(example)/main.c $(filter-out %_test.c,$(wildcard so/*/*.c))
	@build/main $(args) && rm -rf build/main build/main.dSYM
