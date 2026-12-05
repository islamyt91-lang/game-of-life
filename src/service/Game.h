#ifndef GAME_H
#define GAME_H

#include <memory>
#include "Grid.h"
#include "Rule.h"
#include "GridUpdater.h"
#include "Pattern.h"

// Couche SERVICE — orchestre la simulation : possède la grille, la règle
// et la stratégie de mise à jour. Ne sait rien de l'affichage.
class Game {
public:
    Game(Grid grid, std::unique_ptr<Rule> rule, std::unique_ptr<GridUpdater> updater, int maxIterations);

    // Fait une itération. Retourne true si la grille a changé.
    bool step();

    // Fin : grille stable OU nombre max d'itérations atteint
    bool isFinished() const;
    bool isStable() const;

    // Pose un motif pendant l'exécution (relance la simulation si elle était stable)
    void placePattern(const Pattern& pattern, int row, int col);

    const Grid& getGrid() const;
    int getIteration() const;
    int getMaxIterations() const;

private:
    Grid grid;
    std::unique_ptr<Rule> rule;
    std::unique_ptr<GridUpdater> updater;
    int iteration = 0;
    int maxIterations;
    bool stable = false;
};

#endif // GAME_H
