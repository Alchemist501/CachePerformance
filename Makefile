CXX = g++
CXXFLAGS = -std=c++11 -Wall -O2
SRC = src/main.cpp src/cache.cpp src/set.cpp
OBJ = $(SRC:.cpp=.o)
TARGET = sim

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

clean:
	rm -f $(OBJ) $(TARGET)
