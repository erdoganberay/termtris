CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -g -std=c11 -MMD -MP
CPPFLAGS = -Iinclude

TARGET = termtris

SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c, build/%.o, $(SRC))
DEP = $(OBJ:.o=.d)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

build/%.o: src/%.c
	mkdir -p build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

-include $(DEP)

clean:
	rm -rf build $(TARGET)

.PHONY: clean

