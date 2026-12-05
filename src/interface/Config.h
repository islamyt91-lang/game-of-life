#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include "Mode.h"


struct Config {
    std::string inputPath;
    Mode mode = Mode::GRAPHIC;
    int maxIterations = -1;     
    bool toroidal = false;
    bool parallel = false;
    int delayMs = 100;          
    int cellSize = 15;          
};

#endif 