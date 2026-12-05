#ifndef SEQUENTIALUPDATER_H
#define SEQUENTIALUPDATER_H

#include "GridUpdater.h"

<<<<<<< HEAD
// Couche SERVICE — SequentialUpdater
// Mise à jour cellule par cellule, sur un seul thread.
=======
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
class SequentialUpdater : public GridUpdater {
public:
    bool update(Grid& grid, const Rule& rule) override;
};

#endif 
