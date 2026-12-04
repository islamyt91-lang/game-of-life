#include "HighLifeRule.h"
#include "AliveState.h"
#include "DeadState.h"

CellStatePtr HighLifeRule::computeNextState(const CellState& current, int aliveNeighbours) const {
    if (current.isAlive()) {
        return (aliveNeighbours == 2 || aliveNeighbours == 3) ? AliveState::instance()
                                                               : DeadState::instance();
    }
    return (aliveNeighbours == 3 || aliveNeighbours == 6) ? AliveState::instance()
                                                           : DeadState::instance();
}
