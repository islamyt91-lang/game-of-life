#include "GridUpdater.h"

void GridUpdater::computeRows(Grid& grid, const Rule& rule, int firstRow, int lastRow) {
    const int cols = grid.getCols();
    for (int r = firstRow; r < lastRow; ++r) {
        for (int c = 0; c < cols; ++c) {
            Cell& cell = grid.getCell(r, c);
            const int neighbours = grid.countAliveNeighbours(r, c);
            cell.setNextState(rule.computeNextState(cell.getState(), neighbours));
        }
    }
}

bool GridUpdater::applyRows(Grid& grid, int firstRow, int lastRow) {
    bool changed = false;
    const int cols = grid.getCols();
    for (int r = firstRow; r < lastRow; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (grid.getCell(r, c).applyNextState()) {
                changed = true;
            }
        }
    }
    return changed;
}
