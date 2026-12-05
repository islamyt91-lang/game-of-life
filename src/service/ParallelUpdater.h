#ifndef PARALLELUPDATER_H
#define PARALLELUPDATER_H

#include "GridUpdater.h"

<<<<<<< HEAD
// Couche SERVICE — ParallelUpdater (bonus)
// Découpe la grille en bandes de lignes, une bande par thread.
// Chaque thread n'écrit que dans ses propres cellules : pas de verrou nécessaire.
class ParallelUpdater : public GridUpdater {
public:
    // 0 = nombre de cœurs de la machine.
=======

class ParallelUpdater : public GridUpdater {
public:
    
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
    explicit ParallelUpdater(unsigned nbThreads = 0);

    bool update(Grid& grid, const Rule& rule) override;

    unsigned getNbThreads() const;

private:
    unsigned nbThreads;
};

#endif 
