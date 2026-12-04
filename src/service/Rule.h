#ifndef RULE_H
#define RULE_H

#include "CellState.h"

// Couche SERVICE — Rule
// Règle abstraite : calcule le prochain état d'une cellule.
// Hiérarchie indépendante des cellules : on peut ajouter une règle
// sans toucher à Grid, Cell ou Game (principe ouvert/fermé).
class Rule {
public:
    virtual ~Rule() = default;

    virtual CellStatePtr computeNextState(const CellState& current, int aliveNeighbours) const = 0;
};

#endif // RULE_H
