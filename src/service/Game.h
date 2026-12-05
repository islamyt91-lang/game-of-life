#ifndef GAME_H
#define GAME_H

#include <memory>
#include "Grid.h"
#include "Rule.h"
#include "GridUpdater.h"
<<<<<<< HEAD
=======
#include "Pattern.h"

>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)

// Couche SERVICE — Game
// Orchestre la simulation : grille + règle + stratégie de mise à jour.
// Ne sait rien de l'affichage (console ou SFML).
class Game {
public:
<<<<<<< HEAD
    Game(Grid grid, std::unique_ptr<Rule> rule, std::unique_ptr<GridUpdater> updater,
         int maxIterations);

    // Avance d'une génération. Retourne true si la grille a changé.
    // Ne fait rien si la simulation est déjà terminée.
    bool step();

    // Terminée si la grille n'évolue plus ou si maxIterations est atteint.
    bool isFinished() const;
    bool isStable() const;

    const Grid& getGrid() const;
    Grid& getGrid();          // accès en écriture (ex. placement de motifs au clavier)

    int getIteration() const;
    int getMaxIterations() const;

    // À appeler après une modification manuelle de la grille (motif ajouté) :
    // la grille peut de nouveau évoluer.
    void notifyGridChanged();

=======
    Game(Grid grid, std::unique_ptr<Rule> rule, std::unique_ptr<GridUpdater> updater, int maxIterations);

    
    bool step();

    
    bool isFinished() const;
    bool isStable() const;

    
    void placePattern(const Pattern& pattern, int row, int col);

    const Grid& getGrid() const;
    int getIteration() const;
    int getMaxIterations() const;

>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
private:
    Grid grid;
    std::unique_ptr<Rule> rule;
    std::unique_ptr<GridUpdater> updater;
<<<<<<< HEAD
    int iteration;
    int maxIterations;
    bool stable;
=======
    int iteration = 0;
    int maxIterations;
    bool stable = false;
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
};

#endif 
