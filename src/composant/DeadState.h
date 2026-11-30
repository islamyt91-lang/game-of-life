#ifndef DEADSTATE_H
#define DEADSTATE_H

#include "CellState.h"

class DeadState : public CellState {
public:
    bool isAlive() const override;
    char symbol() const override;

    static const CellStatePtr& instance();
};

#endif 
