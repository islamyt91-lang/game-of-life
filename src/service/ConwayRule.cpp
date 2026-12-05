#include "ConwayRule.h"
#include "AliveState.h"
#include "DeadState.h"

CellStatePtr ConwayRule::computeNextState(const CellState& current, int aliveNeighbours) const {
    if (current.isAlive()) {
<<<<<<< HEAD
        return (aliveNeighbours == 2 || aliveNeighbours == 3) ? AliveState::instance()
                                                               : DeadState::instance();
    }
    return (aliveNeighbours == 3) ? AliveState::instance() : DeadState::instance();
=======
        if (aliveNeighbours == 2 || aliveNeighbours == 3) {
            return AliveState::instance();
        }
        return DeadState::instance();
    }
    if (aliveNeighbours == 3) {
        return AliveState::instance();
    }
    return DeadState::instance();
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
}
