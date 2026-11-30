#ifndef OBSTACLEALIVESTATE_H
#define OBSTACLEALIVESTATE_H

#include "AliveState.h"


class ObstacleAliveState : public AliveState {
public:
    bool isObstacle() const override;

    static const CellStatePtr& instance();
};

#endif 
