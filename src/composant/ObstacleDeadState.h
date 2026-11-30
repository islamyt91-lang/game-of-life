#ifndef OBSTACLEDEADSTATE_H
#define OBSTACLEDEADSTATE_H

#include "DeadState.h"

class ObstacleDeadState : public DeadState {
public:
    bool isObstacle() const override;

    static const CellStatePtr& instance();
};

#endif
