#include "SequentialUpdater.h"

bool SequentialUpdater::update(Grid& grid, const Rule& rule) {
    const int rows = grid.getRows();
    const int cols = grid.getCols();

    // 1) Calcul du prochain état de chaque cellule (la grille n'est pas encore modifiée).
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            Cell& cell = grid.getCell(r, c);
            cell.setNextState(rule.computeNextState(cell.getState(),
                                                    grid.countAliveNeighbours(r, c)));
        }
    }

    // 2) Application des nouveaux états.
    bool changed = false;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (grid.getCell(r, c).applyNextState()) {
                changed = true;
            }
        }
    }
    return changed;
}
