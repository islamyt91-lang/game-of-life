#include "PatternLibrary.h"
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
    }
    return it->second;
}

std::vector<char> PatternLibrary::keys() const {
    std::vector<char> result;
    for (const auto& entry : patterns) {
        result.push_back(entry.first);
    }
    return result;
}
