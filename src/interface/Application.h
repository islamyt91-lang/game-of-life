#ifndef APPLICATION_H
#define APPLICATION_H

#include <memory>
#include <string>
#include <vector>
#include "Config.h"
#include "Game.h"
#include "View.h"


class Application {
public:
    Application(int argc, char** argv);

    int run();      

private:
    std::vector<std::string> args;
    Config config;

    void parseArgs();
    Game buildGame() const;
    std::unique_ptr<View> buildView() const;
    std::string outputDirFor(const std::string& inputPath) const;
    static void printUsage();
};

#endif 
