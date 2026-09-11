CXX := g++
CXXFLAGS := -std=c++23 -O2 -Wall -g
SRC := a.cpp
TARGET := a

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $@ $<

run: $(TARGET)
	./$(TARGET)

test: $(TARGET)
	./$(TARGET) < a.in

clean:
	rm -f $(TARGET)