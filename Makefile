CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic
CPPFLAGS = -Iinclude

TARGET = PassageSystem.exe
SOURCES = src/main.c src/kortregister.c

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SOURCES) include/passagesystem.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)