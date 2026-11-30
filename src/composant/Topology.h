#ifndef TOPOLOGY_H
#define TOPOLOGY_H

#include <memory>
#include <vector>
#include "Position.h"


class Topology {
public:
    virtual ~Topology() = default;

    virtual std::vector<Position> neighbours(int row, int col, int rows, int cols) const = 0;

    
    virtual std::unique_ptr<Topology> clone() const = 0;
};

#endif 
