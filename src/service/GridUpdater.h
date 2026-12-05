#ifndef GRIDUPDATER_H
#define GRIDUPDATER_H

#include "Grid.h"
#include "Rule.h"

// Couche SERVICE — stratégie de mise à jour de la grille (une itération).
// La mise à jour se fait en 2 phases :
//   1) calculer le prochain état de TOUTES les cellules
//   2) appliquer ces prochains états
class GridUpdater {
public:
    virtual ~GridUpdater() = default;

    // Retourne true si au moins une cellule a changé
    virtual bool update(Grid& grid, const Rule& rule) = 0;

protected:
    // Outils communs aux filles : traitent les lignes [firstRow, lastRow[
    static void computeRows(Grid& grid, const Rule& rule, int firstRow, int lastRow);
    static bool applyRows(Grid& grid, int firstRow, int lastRow);
};

#endif // GRIDUPDATER_H
