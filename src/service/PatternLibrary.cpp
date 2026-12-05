#include "PatternLibrary.h"
<<<<<<< HEAD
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
=======
#include <cctype>
#include <stdexcept>
#include <string>

namespace {
char normalize(char key) {
    return static_cast<char>(std::toupper(static_cast<unsigned char>(key)));
}
} // namespace

PatternLibrary::PatternLibrary() {
    add('G', Pattern("glider",      {{0,1}, {1,2}, {2,0}, {2,1}, {2,2}}));
    add('B', Pattern("blinker",     {{0,0}, {0,1}, {0,2}}));
    add('T', Pattern("toad",        {{0,1}, {0,2}, {0,3}, {1,0}, {1,1}, {1,2}}));
    add('L', Pattern("lwss",        {{0,1}, {0,4}, {1,0}, {2,0}, {2,4}, {3,0}, {3,1}, {3,2}, {3,3}}));
    add('R', Pattern("r-pentomino", {{0,1}, {0,2}, {1,0}, {1,1}, {2,1}}));
    add('K', Pattern("bloc",        {{0,0}, {0,1}, {1,0}, {1,1}}));
}

void PatternLibrary::add(char key, const Pattern& pattern) {
    patterns.insert_or_assign(normalize(key), pattern);
}

bool PatternLibrary::has(char key) const {
    return patterns.count(normalize(key)) > 0;
}

const Pattern& PatternLibrary::get(char key) const {
    auto it = patterns.find(normalize(key));
    if (it == patterns.end()) {
        throw std::out_of_range(std::string("Aucun motif pour la touche ") + key);
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
    }
    return it->second;
}

<<<<<<< HEAD
const std::map<char, Pattern>& PatternLibrary::getAll() const {
    return patterns;
=======
std::vector<char> PatternLibrary::keys() const {
    std::vector<char> result;
    for (const auto& entry : patterns) {
        result.push_back(entry.first);
    }
    return result;
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
}
