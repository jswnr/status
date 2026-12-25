CXX = c++
CXXFLAGS = -Wall -Wextra -std=c++20
SOURCES = $(wildcard src/*.cpp)
TARGET = status

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: clean
