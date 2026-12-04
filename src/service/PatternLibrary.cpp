#include "PatternLibrary.h"
#include <stdexcept>
#include <string>
#include <utility>

PatternLibrary::PatternLibrary() {
    add('g', Pattern("glider",  {{0, 1}, {1, 2}, {2, 0}, {2, 1}, {2, 2}}));
    add('b', Pattern("blinker", {{0, 0}, {0, 1}, {0, 2}}));
    add('c', Pattern("block",   {{0, 0}, {0, 1}, {1, 0}, {1, 1}}));
    add('t', Pattern("toad",    {{0, 1}, {0, 2}, {0, 3}, {1, 0}, {1, 1}, {1, 2}}));
    add('l', Pattern("lwss",    {{0, 1}, {0, 4}, {1, 0}, {2, 0}, {2, 4},
                                 {3, 0}, {3, 1}, {3, 2}, {3, 3}}));
}

void PatternLibrary::add(char key, Pattern pattern) {
    patterns.insert_or_assign(key, std::move(pattern));
}

bool PatternLibrary::has(char key) const {
    return patterns.find(key) != patterns.end();
}

const Pattern& PatternLibrary::get(char key) const {
    auto it = patterns.find(key);
    if (it == patterns.end()) {
        throw std::out_of_range(std::string("PatternLibrary : aucun motif pour la touche '") +
                                key + "'");
    }
    return it->second;
}

const std::map<char, Pattern>& PatternLibrary::getAll() const {
    return patterns;
}
