CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -g
TARGET   = disaster
SRC      = $(wildcard src/*.cpp)
OBJ      = $(SRC:.cpp=.o)
HDR      = $(wildcard src/*.h)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

src/%.o: src/%.cpp $(HDR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f src/*.o $(TARGET) $(TARGET).exe

.PHONY: all clean
