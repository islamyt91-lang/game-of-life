#include "Pattern.h"
#include <stdexcept>
#include <utility>

Pattern::Pattern(std::string n, std::vector<Position> c)
    : name(std::move(n)), cells(std::move(c)) {
    for (const Position& p : cells) {
        if (p.row < 0 || p.col < 0) {
            throw std::invalid_argument("Pattern : position negative dans le motif " + name);
        }
    }
}

const std::string& Pattern::getName() const {
    return name;
}

const std::vector<Position>& Pattern::getCells() const {
    return cells;
}
