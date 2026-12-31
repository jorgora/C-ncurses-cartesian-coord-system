# cartesian-c-ncurses makefile

# compiler
CC = clang

# preprocessor flags
CPPFLAGS = -Iheaders
CPPFLAGS += -D_POSIX_C_SOURCE=200809L

# compiler flags
CFLAGS = -std=c17
CFLAGS += -Wall -Wextra -Wpedantic
CFLAGS += -Wshadow
CFLAGS += -Wconversion
CFLAGS += -Wsign-conversion
CFLAGS += -Wstrict-prototypes
CFLAGS += -Wmissing-prototypes
CFLAGS += -Wformat=2
CFLAGS += -Wundef
CFLAGS += -Werror=return-type

# linker libraries
LDLIBS = -lncurses -lm

# testing libraries
TEST_LIBS = -lcmocka

# sanitizer flags
SAN_FLAGS = -fsanitize=address,undefined,float-cast-overflow
SAN_FLAGS += -fno-omit-frame-pointer

# name of executable
EXEC = cartesian-c-ncurses

# list all .c files in src
SRC = $(wildcard src/*.c)

# create list of object files
OBJ = $(SRC:.c=.o)

# object files excluding main
CORE = $(filter-out src/main.o,$(OBJ))

# list all testing files
TEST_SRC = $(wildcard tests/test_*.c)

# testing object files
TEST_OBJ = $(TEST_SRC:.c=.o)

# testing executables
TEST_BIN = $(TEST_SRC:.c=)

# dependency files
DEPS = $(OBJ:.o=.d) $(TEST_OBJ:.o=.d)

# targets that do not represent files
.PHONY: all test run clean sanitize

# default target
all: $(EXEC)

# create executable
$(EXEC): $(OBJ)
	$(CC) $(LDFLAGS) $^ -o $@ $(LDLIBS)

# create testing executables
$(TEST_BIN): %: %.o $(CORE)
	$(CC) $(LDFLAGS) $^ -o $@ $(LDLIBS) $(TEST_LIBS)

# compile .c files into .o files
%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

# run all tests
test: $(TEST_BIN)
	@for t in $(TEST_BIN); do ./$$t || exit 1; done

# run program
run: $(EXEC)
	./$(EXEC)

# compile and test with sanitizers
sanitize:
	$(MAKE) clean
	$(MAKE) CFLAGS="$(CFLAGS) -g3 -O1 $(SAN_FLAGS)" \
	        LDFLAGS="$(LDFLAGS) $(SAN_FLAGS)" all test

# remove generated files
clean:
	rm -f $(OBJ) $(TEST_OBJ) $(TEST_BIN) $(DEPS) $(EXEC)

# include automatically generated dependencies
-include $(DEPS)
