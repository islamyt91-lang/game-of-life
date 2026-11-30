#ifndef PATTERN_H
#define PATTERN_H

#include <string>
#include <vector>
#include "Position.h"


class Pattern {
public:
    Pattern(std::string name, std::vector<Position> cells);

    const std::string& getName() const;
    const std::vector<Position>& getCells() const;

private:
    std::string name;
    std::vector<Position> cells;
};

#endif 
