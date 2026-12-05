#ifndef HIGHLIFERULE_H
#define HIGHLIFERULE_H

#include "Rule.h"

<<<<<<< HEAD
// Couche SERVICE — HighLifeRule
// Variante HighLife (B36/S23) : comme Conway, mais une cellule morte
// naît aussi avec 6 voisines vivantes.
=======

>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
class HighLifeRule : public Rule {
public:
    CellStatePtr computeNextState(const CellState& current, int aliveNeighbours) const override;
};

#endif 
