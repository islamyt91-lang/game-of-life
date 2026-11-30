#ifndef RULE_H
#define RULE_H

// Couche SERVICE — Rule
// Rôle : Règle abstraite : calcule le prochain état d'une cellule.
//
// À implémenter (voir diagramme de classes) :
//   virtual ~Rule() = default;
//   virtual std::shared_ptr<const CellState> computeNextState(const CellState& current, int aliveNeighbours) const = 0;

class Rule {
    // TODO
};

#endif // RULE_H
