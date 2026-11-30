#ifndef TOROIDALTOPOLOGY_H
#define TOROIDALTOPOLOGY_H

#include "Topology.h"


class ToroidalTopology : public Topology {
public:
    std::vector<Position> neighbours(int row, int col, int rows, int cols) const override;
    std::unique_ptr<Topology> clone() const override;
};

#endif 
