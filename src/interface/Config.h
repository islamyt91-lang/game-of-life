#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include "Mode.h"

// Couche INTERFACE — options lues dans la ligne de commande
struct Config {
    std::string inputPath;
    Mode mode = Mode::CONSOLE;
    int maxIterations = 100;
    bool toroidal = false;
    bool parallel = false;
};

#endif // CONFIG_H
