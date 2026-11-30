#include "Cell.h"
#include "DeadState.h"
#include <stdexcept>
#include <utility>

Cell::Cell() : Cell(DeadState::instance()) {}

Cell::Cell(CellStatePtr s) : state(std::move(s)) {
    if (!state) {
        throw std::invalid_argument("Cell : etat nul");
    }
    nextState = state;
}

bool Cell::isAlive() const {
    return state->isAlive();
}

bool Cell::isObstacle() const {
    return state->isObstacle();
}

const CellState& Cell::getState() const {
    return *state;
}

const CellStatePtr& Cell::getStatePtr() const {
    return state;
}

void Cell::setState(CellStatePtr s) {
    if (!s) {
        throw std::invalid_argument("Cell::setState : etat nul");
    }
    state = std::move(s);
    nextState = state;
}

void Cell::setNextState(CellStatePtr s) {
    if (!s) {
        throw std::invalid_argument("Cell::setNextState : etat nul");
    }
    if (state->isObstacle()) {
        return;                 
    }
    nextState = std::move(s);
}

bool Cell::applyNextState() {
    const bool changed = (nextState->isAlive() != state->isAlive());
    state = nextState;
    return changed;
}
