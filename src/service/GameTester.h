#ifndef GAMETESTER_H
#define GAMETESTER_H

#include <memory>
#include <string>
#include <vector>
#include "Grid.h"
#include "Rule.h"
#include "GridUpdater.h"

// Couche SERVICE — tests unitaires.
// testGrid : lance 'iterations' itérations (règle de Conway) sur 'initial'
// et vérifie que le résultat est égal à 'expected'.
class GameTester {
public:
    bool testGrid(const Grid& initial, const Grid& expected, int iterations,
                  const std::string& name = "test", bool parallel = false) const;

    // Même chose avec une règle et un updater choisis
    bool testGrid(const Grid& initial, const Grid& expected, int iterations,
                  const std::string& name, std::unique_ptr<Rule> rule,
                  std::unique_ptr<GridUpdater> updater) const;

    // Même chose à partir de deux fichiers au format d'entrée
    bool testFiles(const std::string& initialPath, const std::string& expectedPath, int iterations) const;

    // Lance la batterie de tests intégrée. Retourne true si tout passe.
    bool runAll() const;

    // Construit une grille à partir de texte : '.' morte, 'X' vivante,
    // '#' obstacle mort, 'O' obstacle vivant
    static Grid fromText(const std::vector<std::string>& lines, bool toroidal = false);
    static std::string toText(const Grid& grid);

private:
    bool report(bool ok, const std::string& name) const;
};

#endif // GAMETESTER_H
