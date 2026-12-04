#include "Game.h"
#include <stdexcept>
#include <utility>

Game::Game(Grid g, std::unique_ptr<Rule> r, std::unique_ptr<GridUpdater> u, int maxIt)
    : grid(std::move(g)), rule(std::move(r)), updater(std::move(u)),
      iteration(0), maxIterations(maxIt), stable(false) {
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
        stable = true;
    }
    return changed;
}

bool Game::isFinished() const {
    return stable || iteration >= maxIterations;
}

bool Game::isStable() const {
    return stable;
}

const Grid& Game::getGrid() const {
    return grid;
}

Grid& Game::getGrid() {
    return grid;
}

int Game::getIteration() const {
    return iteration;
}

int Game::getMaxIterations() const {
    return maxIterations;
}

void Game::notifyGridChanged() {
    stable = false;
}
