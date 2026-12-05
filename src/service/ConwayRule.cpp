#include "ConwayRule.h"
#include "AliveState.h"
#include "DeadState.h"

CellStatePtr ConwayRule::computeNextState(const CellState& current, int aliveNeighbours) const {
    if (current.isAlive()) {
        if (aliveNeighbours == 2 || aliveNeighbours == 3) {
            return AliveState::instance();
        }
        return DeadState::instance();
    }
    if (aliveNeighbours == 3) {
        return AliveState::instance();
    }
    return DeadState::instance();
}
