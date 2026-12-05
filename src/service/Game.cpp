#include "Game.h"
#include <stdexcept>
#include <utility>

<<<<<<< HEAD
Game::Game(Grid g, std::unique_ptr<Rule> r, std::unique_ptr<GridUpdater> u, int maxIt)
    : grid(std::move(g)), rule(std::move(r)), updater(std::move(u)),
      iteration(0), maxIterations(maxIt), stable(false) {
=======
Game::Game(Grid g, std::unique_ptr<Rule> r, std::unique_ptr<GridUpdater> u, int maxIter)
    : grid(std::move(g)), rule(std::move(r)), updater(std::move(u)), maxIterations(maxIter) {
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
    if (!rule) {
        throw std::invalid_argument("Game : regle nulle");
    }
    if (!updater) {
        throw std::invalid_argument("Game : updater nul");
    }
    if (maxIterations < 0) {
        throw std::invalid_argument("Game : nombre d'iterations negatif");
    }
}

bool Game::step() {
    if (isFinished()) {
        return false;
    }
    const bool changed = updater->update(grid, *rule);
    ++iteration;
    if (!changed) {
<<<<<<< HEAD
        stable = true;
=======
        stable = true;     
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
    }
    return changed;
}

bool Game::isFinished() const {
    return stable || iteration >= maxIterations;
}

bool Game::isStable() const {
    return stable;
}

<<<<<<< HEAD
const Grid& Game::getGrid() const {
    return grid;
}

Grid& Game::getGrid() {
=======
void Game::placePattern(const Pattern& pattern, int row, int col) {
    grid.placePattern(pattern, row, col);
    stable = false;
}

const Grid& Game::getGrid() const {
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
    return grid;
}

int Game::getIteration() const {
    return iteration;
}

int Game::getMaxIterations() const {
    return maxIterations;
}
<<<<<<< HEAD

void Game::notifyGridChanged() {
    stable = false;
}
=======
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
