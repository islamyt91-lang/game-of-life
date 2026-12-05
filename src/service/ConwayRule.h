#ifndef CONWAYRULE_H
#define CONWAYRULE_H

#include "Rule.h"

<<<<<<< HEAD
// Couche SERVICE — ConwayRule
// Règles de Conway (B3/S23) :
//   - morte avec exactement 3 voisines vivantes -> vivante
//   - vivante avec 2 ou 3 voisines vivantes     -> reste vivante, sinon meurt
=======

>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
class ConwayRule : public Rule {
public:
    CellStatePtr computeNextState(const CellState& current, int aliveNeighbours) const override;
};

#endif 