CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11
TARGET = duel

all: $(TARGET)
	./$(TARGET)

$(TARGET): main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
