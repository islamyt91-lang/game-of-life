#include "ConsoleView.h"
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <utility>

ConsoleView::ConsoleView(std::unique_ptr<GridWriter> w, std::string dir)
    : writer(std::move(w)), outputDir(std::move(dir)) {
    if (!writer) {
        throw std::invalid_argument("ConsoleView : writer nul");
    }
}

std::string ConsoleView::fileFor(int iteration) const {
    return (std::filesystem::path(outputDir) / ("iteration_" + std::to_string(iteration) + ".txt")).string();
}

void ConsoleView::run(Game& game) {
    std::filesystem::create_directories(outputDir);

    writer->write(game.getGrid(), fileFor(0));               
    while (!game.isFinished()) {
        game.step();
        writer->write(game.getGrid(), fileFor(game.getIteration()));
    }

    std::cout << game.getIteration() << " iteration(s) ecrite(s) dans " << outputDir << "/\n";
    if (game.isStable()) {
        std::cout << "Arret : l'automate n'evolue plus (stable a l'iteration "
                  << game.getIteration() << ").\n";
    } else {
        std::cout << "Arret : nombre maximal d'iterations atteint ("
                  << game.getMaxIterations() << ").\n";
    }
}
