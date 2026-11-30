#include "AliveState.h"

bool AliveState::isAlive() const {
    return true;
}

char AliveState::symbol() const {
    return '1';
}

const CellStatePtr& AliveState::instance() {
    static const CellStatePtr inst = std::make_shared<const AliveState>();
    return inst;
}
