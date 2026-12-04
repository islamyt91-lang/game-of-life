#ifndef GAMETESTER_H
#define GAMETESTER_H

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "Grid.h"
#include "Rule.h"
#include "GridUpdater.h"

// Couche SERVICE — GameTester
// Tests unitaires : vérifie l'état de la grille après n itérations.
class GameTester {
public:
    // Fait évoluer 'initial' pendant 'iterations' générations (Conway, séquentiel)
    // et compare le résultat à 'expected'.
    bool testGrid(const Grid& initial, const Grid& expected, int iterations) const;

    // Même chose avec une règle et une stratégie de mise à jour choisies.
    bool testGrid(const Grid& initial, const Grid& expected, int iterations,
                  std::unique_ptr<Rule> rule, std::unique_ptr<GridUpdater> updater) const;

    // Lance tous les tests, affiche le résultat de chacun. true si tout passe.
    bool runAll(std::ostream& out = std::cout) const;

    // Construit une grille depuis des lignes de texte, un caractère par cellule :
    //   '0' morte, '1' vivante, '2' obstacle mort, '3' obstacle vivant.
    static Grid makeGrid(const std::vector<std::string>& lines, bool toroidal = false);
};

#endif // GAMETESTER_H
