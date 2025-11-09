CC = gcc

# -- build profile --
#
# to compile a debug, run:
#     make PROFILE=debug
#
# to compile a release, run:
#     make
#     make PROFILE=release
#
PROFILE ?= release

# -- base flags --
BASE_CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -I./src
BASE_LDFLAGS =

# -- security flags --
SEC_CFLAGS = -fstack-protector-all -D_FORTIFY_SOURCE=2
SEC_LDFLAGS = -Wl,-z,relro,-z,now

# -- profile-specific flags --
R_CFLAGS = -O2
R_LDFLAGS =

D_CFLAGS = -g -O0
D_LDFLAGS =

# -- combine flags based on selected profile --
ifeq ($(PROFILE), debug)
    OPT_CFLAGS = $(D_CFLAGS)
    OPT_LDFLAGS = $(D_LDFLAGS)
else
    OPT_CFLAGS = $(R_CFLAGS) $(SEC_CFLAGS)
    OPT_LDFLAGS = $(R_LDFLAGS) $(SEC_LDFLAGS)
endif

# -- final flags --
CFLAGS = $(BASE_CFLAGS) $(OPT_CFLAGS)
LDFLAGS = $(BASE_LDFLAGS) $(OPT_LDFLAGS)

# -- files --
TARGET = bin/pswdgn
SRCS = $(wildcard src/*.c)
OBJS = $(patsubst src/%.c, obj/%.o, $(SRCS))

# -- rules --
.PHONY: all
all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p bin
	@echo "-- Linking ($(PROFILE))..."
	$(CC) $(LDFLAGS) -o $(TARGET) $(OBJS)
	@echo "-- DONE: ./$(TARGET)"

obj/%.o: src/%.c
	@mkdir -p obj
	@echo "-- Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -f $(TARGET) $(OBJS) src/*.o

.PHONY: test
test: all
	@echo "-- Running basic tests..."
	@./tests/run_ent.sh ./$(TARGET)
	@./tests/run_gzip.sh ./$(TARGET)
	@echo "-- To run dieharder (takes time), run: ./tests/run_dieharder.sh ./$(TARGET)"

.PHONY: format
format:
	clang-format -i -style=file src/*.c src/*.h
