#ifndef GRIDUPDATER_H
#define GRIDUPDATER_H

#include "Grid.h"
#include "Rule.h"
<<<<<<< HEAD
=======

>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)

// Couche SERVICE — GridUpdater
// Stratégie abstraite de mise à jour de la grille (pattern Strategy).
// Toute implémentation doit d'abord calculer le prochain état de TOUTES
// les cellules, puis l'appliquer, pour ne pas fausser le voisinage.
class GridUpdater {
public:
    virtual ~GridUpdater() = default;

<<<<<<< HEAD
    // Retourne true si au moins une cellule a changé d'état.
    virtual bool update(Grid& grid, const Rule& rule) = 0;
=======
    
    virtual bool update(Grid& grid, const Rule& rule) = 0;

protected:
    
    static void computeRows(Grid& grid, const Rule& rule, int firstRow, int lastRow);
    static bool applyRows(Grid& grid, int firstRow, int lastRow);
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
};

#endif 
