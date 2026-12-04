#ifndef PARALLELUPDATER_H
#define PARALLELUPDATER_H

#include "GridUpdater.h"

// Couche SERVICE — ParallelUpdater (bonus)
// Découpe la grille en bandes de lignes, une bande par thread.
// Chaque thread n'écrit que dans ses propres cellules : pas de verrou nécessaire.
class ParallelUpdater : public GridUpdater {
public:
    // 0 = nombre de cœurs de la machine.
    explicit ParallelUpdater(unsigned nbThreads = 0);

    bool update(Grid& grid, const Rule& rule) override;

    unsigned getNbThreads() const;

private:
    unsigned nbThreads;
};

#endif // PARALLELUPDATER_H
