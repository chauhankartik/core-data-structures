CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -Werror=implicit-function-declaration -g -O1 -Iinclude
SANFLAGS := -fsanitize=address,undefined -fno-omit-frame-pointer
LDFLAGS := -lm

BUILD_DIR := build
MODULES := dyn_array linked_list stack_queue ring_buffer \
           hash_map \
           binary_heap bst avl_tree trie union_find \
           graph \
           lru_cache fenwick_tree segment_tree bloom_filter

# Extra dependencies between C modules (e.g. lru_cache may use hash_map)
DEPS_lru_cache := hash_map
DEPS_graph     := union_find binary_heap

.PHONY: build test san clean

build: $(patsubst %,$(BUILD_DIR)/test_%,$(MODULES))
	@echo "[c] Built all $(words $(MODULES)) test binaries"

define TEST_RULE
$(BUILD_DIR)/test_$(1): src/$(1).c tests/test_$(1).c include/$(1).h include/test_harness.h $(patsubst %,src/%.c,$(DEPS_$(1)))
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(EXTRA_FLAGS) src/$(1).c $(patsubst %,src/%.c,$(DEPS_$(1))) tests/test_$(1).c -o $$@ $(LDFLAGS)
endef

$(foreach m,$(MODULES),$(eval $(call TEST_RULE,$(m))))

test:
	@if [ -n "$(MODULE)" ]; then \
		$(MAKE) --no-print-directory $(BUILD_DIR)/test_$(MODULE) && ./$(BUILD_DIR)/test_$(MODULE); \
	else \
		passed=0; failed=0; \
		for m in $(MODULES); do \
			echo ""; \
			echo "=== C: $$m ==="; \
			$(MAKE) --no-print-directory $(BUILD_DIR)/test_$$m || { failed=$$((failed+1)); continue; }; \
			if ./$(BUILD_DIR)/test_$$m; then passed=$$((passed+1)); else failed=$$((failed+1)); fi; \
		done; \
		echo ""; \
		echo "[c] Modules passed: $$passed / $$(echo $(MODULES) | wc -w) (failed: $$failed)"; \
		[ $$failed -eq 0 ]; \
	fi

san:
	@$(MAKE) --no-print-directory EXTRA_FLAGS="$(SANFLAGS)" BUILD_DIR=build-san test MODULE="$(MODULE)"

clean:
	@rm -rf build build-san
