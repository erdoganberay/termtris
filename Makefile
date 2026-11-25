CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -g -std=c11
TARGET = game

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $(SRC)

clean:
	rm -f $(TARGET)
.PHONY: clean

