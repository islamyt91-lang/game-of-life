#ifndef CELL_H
#define CELL_H

#include "CellState.h"

// Couche COMPOSANT — une cellule de la grille.
// Le prochain état est calculé pour toute la grille avant d'être appliqué
// (sinon les cellules déjà modifiées fausseraient le calcul des voisines).
class Cell {
public:
    Cell();                                 // morte par défaut
    explicit Cell(CellStatePtr state);

    bool isAlive() const;
    bool isObstacle() const;
    const CellState& getState() const;
    const CellStatePtr& getStatePtr() const;

    void setState(CellStatePtr state);      // changement immédiat (chargement, motifs)
    void setNextState(CellStatePtr state);  // ignoré si la cellule est un obstacle
    bool applyNextState();                  // true si l'état a changé

private:
    CellStatePtr state;
    CellStatePtr nextState;
};

#endif // CELL_H
