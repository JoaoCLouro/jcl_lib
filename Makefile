CC = clang
CFLAGS = -O3 -fPIC -I./include
LDFLAGS = -shared

SRC_DIR = ./src
INC_DIR = ./include
LIB_DIR = ./lib
BUILD_DIR = ./build

BENCH_DIR = ./bench
BENCH_BIN_DIR = ./bench/bin


TEST_DIR = ./tests
TEST_BIN_DIR = ./tests/bin

LIB_BASE = $(LIB_DIR)/libbase.so
LIB_ARENA = $(LIB_DIR)/libarena.so
LIB_DEQUE = $(LIB_DIR)/libdeque.so
# Add other libs


SHARED_LIBS = $(LIB_BASE) $(LIB_ARENA) $(LIB_DEQUE)

TEST_SRCS = $(wildcard $(TEST_DIR)/*.c)
TEST_BINS = $(TEST_SRCS:$(TEST_DIR)/%.c=$(TEST_BIN_DIR)/%)
TEST_LIBS = -larena -ldeque -lbase

BENCH_SRCS = $(shell find $(BENCH_DIR) -name '*.c' -not -path '$(BENCH_BIN_DIR)/*')
BENCH_BINS = $(BENCH_SRCS:$(BENCH_DIR)/%.c=$(BENCH_BIN_DIR)/%)
BENCH_LIBS = -larena -ldeque -lbase # Adds other libs as created

.PHONY: all directories test bench clean

all: directories $(SHARED_LIBS) $(TEST_BINS) $(BENCH_BINS)

directories:
	@mkdir -p $(LIB_DIR)
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(TEST_BIN_DIR)
	@mkdir -p $(BENCH_BIN_DIR)

# Rule to compile execution .c files to .o files automatically
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# All other libs depend on base
$(LIB_BASE): $(BUILD_DIR)/base.o
	$(CC) $(LDFLAGS) -o $@ $<

$(LIB_ARENA): $(BUILD_DIR)/arena.o $(LIB_BASE)
	$(CC) $(LDFLAGS) -o $@ $< -L$(LIB_DIR) -lbase -Wl,-rpath,'$$ORIGIN'

# The deque has no dependency on base
$(LIB_DEQUE): $(BUILD_DIR)/deque.o
	$(CC) $(LDFLAGS) -o $@ $<



# Rule to compile AND link test executables against the custom libraries
$(TEST_BIN_DIR)/%: $(TEST_DIR)/%.c $(SHARED_LIBS)
	$(CC) -O3 -I./include $< -o $@ -L$(LIB_DIR) $(TEST_LIBS) -Wl,-rpath=$$(pwd)/$(LIB_DIR)

# Rule to compile AND link benchmark executables against the custom libraries
$(BENCH_BIN_DIR)/%: $(BENCH_DIR)/%.c $(SHARED_LIBS)
	@mkdir -p $(dir $@)
	$(CC) -O3 -I./include $< -o $@ -L$(LIB_DIR) $(BENCH_LIBS) -Wl,-rpath=$$(pwd)/$(LIB_DIR)



test: all
	@echo "Running tests..."
	@for test in $(TEST_BINS); do \
		echo "=> Executing $$test"; \
		./$$test || exit 1; \
	done


bench: all
	@echo "Running BenchMarks..."
	@for bench in $(BENCH_BINS); do \
		echo "=> Running $$bench"; \
		./$$bench || exit 1; \
	done


clean:
	rm -rf $(BUILD_DIR)/* $(LIB_DIR)/*
	@echo "Cleaned execution build and lib folders."
	rm -rf $(TEST_BIN_DIR)/*
	@echo "Cleaned test bin folders."
	rm -rf $(BENCH_BIN_DIR)/*
	@echo "Cleaned bench bin folders."