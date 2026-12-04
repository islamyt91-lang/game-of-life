#ifndef HIGHLIFERULE_H
#define HIGHLIFERULE_H

#include "Rule.h"

// Couche SERVICE — HighLifeRule
// Variante HighLife (B36/S23) : comme Conway, mais une cellule morte
// naît aussi avec 6 voisines vivantes.
class HighLifeRule : public Rule {
public:
    CellStatePtr computeNextState(const CellState& current, int aliveNeighbours) const override;
};

#endif // HIGHLIFERULE_H
