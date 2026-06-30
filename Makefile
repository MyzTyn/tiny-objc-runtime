CLANG := clang
BUILD_DIR := build
RUNTIME_SRCS := runtime.c objc_msgSend.s
OBJCFLAGS := -fno-objc-arc

EXAMPLES := hello_world math
EXAMPLE_BINS := $(addprefix $(BUILD_DIR)/,$(EXAMPLES))

.PHONY: all run clean

all: run

run: $(EXAMPLE_BINS)
	./$(BUILD_DIR)/hello_world
	@printf '\n'
	./$(BUILD_DIR)/math

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/hello_world: $(BUILD_DIR) $(RUNTIME_SRCS) examples/hello_world.m runtime.h
	$(CLANG) $(OBJCFLAGS) examples/hello_world.m $(RUNTIME_SRCS) -o $@

$(BUILD_DIR)/math: $(BUILD_DIR) $(RUNTIME_SRCS) examples/math.m runtime.h
	$(CLANG) $(OBJCFLAGS) examples/math.m $(RUNTIME_SRCS) -o $@

clean:
	rm -rf $(BUILD_DIR)
