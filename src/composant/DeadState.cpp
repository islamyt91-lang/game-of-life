#include "DeadState.h"

bool DeadState::isAlive() const {
    return false;
}

char DeadState::symbol() const {
    return '0';
}

const CellStatePtr& DeadState::instance() {
    static const CellStatePtr inst = std::make_shared<const DeadState>();
    return inst;
}
