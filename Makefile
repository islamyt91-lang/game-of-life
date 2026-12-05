CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -Isrc/composant -Isrc/service -Isrc/interface
LDLIBS   := -lsfml-graphics -lsfml-window -lsfml-system -pthread

CORE_SRC := $(wildcard src/composant/*.cpp src/service/*.cpp)
UI_SRC   := $(wildcard src/interface/*.cpp)
CORE_OBJ := $(CORE_SRC:%.cpp=build/%.o)
UI_OBJ   := $(UI_SRC:%.cpp=build/%.o)

all: jeu_de_la_vie

# Programme principal (console + graphique)
jeu_de_la_vie: $(CORE_OBJ) $(UI_OBJ) build/src/main.o
	$(CXX) $^ -o $@ $(LDLIBS)

# Tests unitaires : n'ont besoin ni de l'interface ni de SFML
tests: run_tests
run_tests: $(CORE_OBJ) build/tests/main_tests.o
	$(CXX) $^ -o $@ -pthread

build/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf build jeu_de_la_vie run_tests

.PHONY: all tests clean
