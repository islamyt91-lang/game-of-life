#ifndef ALIVESTATE_H
#define ALIVESTATE_H

#include "CellState.h"

class AliveState : public CellState {
public:
    bool isAlive() const override;
    char symbol() const override;

    static const CellStatePtr& instance();
};

#endif 
