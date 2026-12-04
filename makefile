CXX 	:= g++
CXXFLAGS:= -std=c++17 -O0 -Wall -Wextra
TARGET 	:= matrix
SRC		:= matrix.cpp

.Phony: all run clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $TARGET

run: $(TARGET): $(SRC)
	./$(TARGET)

clean:
	rm -f $(TARGET)