#ifndef CELLSTATE_H
#define CELLSTATE_H

#include <memory>


class CellState {
public:
    virtual ~CellState() = default;

    virtual bool isAlive() const = 0;
    virtual bool isObstacle() const { return false; }
    virtual char symbol() const = 0;   
};

using CellStatePtr = std::shared_ptr<const CellState>;

#endif 
