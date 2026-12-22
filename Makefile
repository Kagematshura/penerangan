CC      = gcc
CFLAGS  = -std=c99 -Wall -Wextra -Iinclude
SRC     = $(wildcard src/*.c src/db/*.c src/ui/*.c)
TARGET  = penerangan

$(TARGET): $(SRC) $(wildcard include/*.h)
	$(CC) $(CFLAGS) $(SRC) -o $@

clean:
	rm -f $(TARGET)
