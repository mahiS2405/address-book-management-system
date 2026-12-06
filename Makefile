CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11
TARGET  := addbook
SRCS    := main.c contact.c validate.c
OBJS    := $(SRCS:.c=.o)

TEST_BIN := test_addressbook
TEST_SRCS := tests/test_addressbook.c contact.c validate.c

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

test: $(TARGET)
	$(CC) $(CFLAGS) -I. -o $(TEST_BIN) $(TEST_SRCS)
	./$(TEST_BIN)
	@rm -f $(TEST_BIN)
	@sh tests/test_cli.sh

clean:
	rm -f $(OBJS) $(TARGET) $(TEST_BIN) a.out *.exe
