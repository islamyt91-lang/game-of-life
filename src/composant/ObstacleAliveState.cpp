#include "ObstacleAliveState.h"

bool ObstacleAliveState::isObstacle() const {
    return true;
}

const CellStatePtr& ObstacleAliveState::instance() {
    static const CellStatePtr inst = std::make_shared<const ObstacleAliveState>();
    return inst;
}
