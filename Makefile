CC = cc
CFLAGS = -Wall -Wextra -std=c11
SOURCES = $(wildcard src/*.c)
TARGET = status

YYJSON_CONFIG = $(shell pkg-config --cflags --libs yyjson)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(YYJSON_CONFIG) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: clean
