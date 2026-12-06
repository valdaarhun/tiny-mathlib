SRC_DIR := ./src
BUILD_DIR := ./build
INC_DIR := $(SRC_DIR)
TMP_DIR := /tmp

SRC := $(shell find $(SRC_DIR) -name "*.c")
OBJ := $(SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
DEP := $(OBJ:.o=.d)
LIB := libtinymath.so

INC_FLAG := $(addprefix -I,$(INC_DIR))
CFLAGS := -Wall -MMD -MP -fPIC $(INC_FLAG)

TEST_DIR := ./test
TEST_SRC := $(shell find $(TEST_DIR) -name "*.c")
TEST_BIN := $(TEST_SRC:$(TEST_DIR)/%.c=$(TEST_DIR)/%)
TEST_CFLAGS := -Wall $(INC_FLAG)
TEST_LFLAGS := -Wl,-rpath=$(TMP_DIR) -L $(TMP_DIR) -ltinymath

.PHONY: all
all: $(LIB)

$(LIB): $(OBJ)
	$(CC) $(CFLAGS) -shared -o $@ $^
	$(MAKE) install

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -o $@ -c $<

.PHONY: install
install: $(LIB)
	mv $(LIB) $(TMP_DIR)

.PHONY: clean
clean:
	$(RM) $(LIB)
	$(RM) $(TMP_DIR)/$(LIB)
	$(RM) $(TEST_BIN)
	$(RM) -r $(BUILD_DIR)

.PHONY: test
test: $(LIB) $(TEST_BIN)

$(TEST_DIR)/%: $(TEST_DIR)/%.c
	$(CC) $(TEST_CFLAGS) -o $@ $^ $(TEST_LFLAGS)

-include $(DEP)
