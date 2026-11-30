CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -Isrc/composant -Isrc/service -Isrc/interface
LDLIBS   := -lsfml-graphics -lsfml-window -lsfml-system -pthread

SRC      := $(wildcard src/composant/*.cpp src/service/*.cpp src/interface/*.cpp)
OBJ      := $(SRC:%.cpp=build/%.o)

all: jeu_de_la_vie

jeu_de_la_vie: $(OBJ) build/src/main.o
	$(CXX) $^ -o $@ $(LDLIBS)

tests: $(OBJ) build/tests/main_tests.o
	$(CXX) $^ -o run_tests $(LDLIBS)

build/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf build jeu_de_la_vie run_tests

.PHONY: all tests clean
