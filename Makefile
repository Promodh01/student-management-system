CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET   = student_management
SRC      = student_management.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET) students.dat

run: all
	./$(TARGET)

.PHONY: all clean run
