#include "HighLifeRule.h"
#include "AliveState.h"
#include "DeadState.h"

CellStatePtr HighLifeRule::computeNextState(const CellState& current, int aliveNeighbours) const {
    if (current.isAlive()) {
        if (aliveNeighbours == 2 || aliveNeighbours == 3) {
            return AliveState::instance();
        }
        return DeadState::instance();
    }
    if (aliveNeighbours == 3 || aliveNeighbours == 6) {
        return AliveState::instance();
    }
    return DeadState::instance();
}
