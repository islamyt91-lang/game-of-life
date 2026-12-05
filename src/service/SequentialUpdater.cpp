#include "SequentialUpdater.h"

bool SequentialUpdater::update(Grid& grid, const Rule& rule) {
    computeRows(grid, rule, 0, grid.getRows());   // phase 1 : calcul
    return applyRows(grid, 0, grid.getRows());    // phase 2 : application
}
