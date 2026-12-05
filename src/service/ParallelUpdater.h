#ifndef PARALLELUPDATER_H
#define PARALLELUPDATER_H

#include "GridUpdater.h"

// Couche SERVICE — mise à jour parallèle (bonus) : la grille est découpée en
// bandes de lignes, chaque bande est traitée par un thread.
// Sans risque : en phase 1 chaque thread ne LIT que les états actuels et
// n'ÉCRIT que le prochain état de ses propres cellules.
class ParallelUpdater : public GridUpdater {
public:
    // nbThreads = 0 -> nombre de coeurs de la machine
    explicit ParallelUpdater(unsigned nbThreads = 0);

    bool update(Grid& grid, const Rule& rule) override;

    unsigned getNbThreads() const;

private:
    unsigned nbThreads;
};

#endif // PARALLELUPDATER_H
