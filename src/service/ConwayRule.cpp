#include "ConwayRule.h"
#include "AliveState.h"
#include "DeadState.h"

CellStatePtr ConwayRule::computeNextState(const CellState& current, int aliveNeighbours) const {
    if (current.isAlive()) {
        return (aliveNeighbours == 2 || aliveNeighbours == 3) ? AliveState::instance()
                                                               : DeadState::instance();
    }
    return (aliveNeighbours == 3) ? AliveState::instance() : DeadState::instance();
}
