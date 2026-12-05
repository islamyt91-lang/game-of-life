#ifndef RULE_H
#define RULE_H

#include "CellState.h"

// Couche SERVICE — règle abstraite : calcule le prochain état d'une cellule
// à partir de son état actuel et du nombre de voisines vivantes.
class Rule {
public:
    virtual ~Rule() = default;

    virtual CellStatePtr computeNextState(const CellState& current, int aliveNeighbours) const = 0;
};

#endif // RULE_H
