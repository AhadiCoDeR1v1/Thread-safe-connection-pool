CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -pthread
SRC = src/Connection.cpp src/PoolManager.cpp src/main.cpp
OBJ = $(SRC:.cpp=.o)
TARGET = pool_manager

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

clean:
	rm -f src/*.o $(TARGET)
