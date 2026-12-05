#ifndef VIEW_H
#define VIEW_H

#include "Game.h"


class View {
public:
    virtual ~View() = default;

    virtual void run(Game& game) = 0;
};

#endif 
