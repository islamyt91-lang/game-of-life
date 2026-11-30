#include "ObstacleDeadState.h"

bool ObstacleDeadState::isObstacle() const {
    return true;
}

const CellStatePtr& ObstacleDeadState::instance() {
    static const CellStatePtr inst = std::make_shared<const ObstacleDeadState>();
    return inst;
}
