CC      = clang
CFLAGS  = -std=c11 -Wall -Wextra -g
LDFLAGS = -lm

SRC     = src/Records/Records.c src/intersection.c
OBJ     = $(SRC:.c=.o)

TARGET  = Intersection

TEST_SRC  = tests/intersectionTest.c tests/segments.c
TEST_BIN  = intersectionTest
TEST_LIBS = -lcunit

.PHONY: all test clean

all: $(TARGET)

$(TARGET): src/main.c $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

test: $(TEST_BIN)
	./$(TEST_BIN)

$(TEST_BIN): $(TEST_SRC) $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS) $(TEST_LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJ) $(TARGET) $(TEST_BIN)
