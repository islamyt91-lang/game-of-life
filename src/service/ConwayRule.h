#ifndef CONWAYRULE_H
#define CONWAYRULE_H

#include "Rule.h"

// Couche SERVICE — ConwayRule
// Règles de Conway (B3/S23) :
//   - morte avec exactement 3 voisines vivantes -> vivante
//   - vivante avec 2 ou 3 voisines vivantes     -> reste vivante, sinon meurt
class ConwayRule : public Rule {
public:
    CellStatePtr computeNextState(const CellState& current, int aliveNeighbours) const override;
};

#endif // CONWAYRULE_H
