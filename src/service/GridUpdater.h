#ifndef GRIDUPDATER_H
#define GRIDUPDATER_H

#include "Grid.h"
#include "Rule.h"

// Couche SERVICE — GridUpdater
// Stratégie abstraite de mise à jour de la grille (pattern Strategy).
// Toute implémentation doit d'abord calculer le prochain état de TOUTES
// les cellules, puis l'appliquer, pour ne pas fausser le voisinage.
class GridUpdater {
public:
    virtual ~GridUpdater() = default;

    // Retourne true si au moins une cellule a changé d'état.
    virtual bool update(Grid& grid, const Rule& rule) = 0;
};

#endif // GRIDUPDATER_H
