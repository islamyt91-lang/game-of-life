#ifndef GAME_H
#define GAME_H

// Couche SERVICE — Game
// Rôle : Orchestre la simulation : grille + règle + updater.
//
// À implémenter (voir diagramme de classes) :
//   - grid : Grid
//   - rule : std::unique_ptr<Rule>
//   - updater : std::unique_ptr<GridUpdater>
//   - iteration, maxIterations : int
//   - stable : bool
//   Game(Grid grid, std::unique_ptr<Rule>, std::unique_ptr<GridUpdater>, int maxIterations)
//   bool step()
//   bool isFinished() const
//   const Grid& getGrid() const
//   int getIteration() const

class Game {
    // TODO
};

#endif // GAME_H
