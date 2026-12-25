CC = cc
CFLAGS = -Wall -Wextra -std=c11
SOURCES = $(wildcard src/*.c)
TARGET = status

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: clean
