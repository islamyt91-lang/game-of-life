#ifndef HIGHLIFERULE_H
#define HIGHLIFERULE_H

#include "Rule.h"

// Couche SERVICE — variante HighLife (B36/S23) : comme Conway, mais une cellule
// morte naît aussi avec 6 voisines. Montre qu'on peut changer de règle sans
// toucher au reste du programme (principe ouvert/fermé).
class HighLifeRule : public Rule {
public:
    CellStatePtr computeNextState(const CellState& current, int aliveNeighbours) const override;
};

#endif // HIGHLIFERULE_H
