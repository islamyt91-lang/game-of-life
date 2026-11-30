#ifndef BOUNDEDTOPOLOGY_H
#define BOUNDEDTOPOLOGY_H

#include "Topology.h"

class BoundedTopology : public Topology {
public:
    std::vector<Position> neighbours(int row, int col, int rows, int cols) const override;
    std::unique_ptr<Topology> clone() const override;
};

#endif 
