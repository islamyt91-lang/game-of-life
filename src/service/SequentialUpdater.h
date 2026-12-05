#ifndef SEQUENTIALUPDATER_H
#define SEQUENTIALUPDATER_H

#include "GridUpdater.h"

// Couche SERVICE — mise à jour classique, cellule par cellule, sur un seul thread.
class SequentialUpdater : public GridUpdater {
public:
    bool update(Grid& grid, const Rule& rule) override;
};

#endif // SEQUENTIALUPDATER_H
