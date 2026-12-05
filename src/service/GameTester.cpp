#include "GameTester.h"
#include "Game.h"
#include "ConwayRule.h"
#include "HighLifeRule.h"
#include "SequentialUpdater.h"
#include "ParallelUpdater.h"
#include "FileGridReader.h"
#include "FileGridWriter.h"
#include "AliveState.h"
#include "DeadState.h"
#include "ObstacleAliveState.h"
#include "ObstacleDeadState.h"
#include "ToroidalTopology.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <stdexcept>

// ---------------------------------------------------------------- outils

bool GameTester::report(bool ok, const std::string& name) const {
    std::cout << (ok ? "[ OK ]   " : "[ECHEC]  ") << name << '\n';
    return ok;
}

Grid GameTester::fromText(const std::vector<std::string>& lines, bool toroidal) {
    if (lines.empty() || lines[0].empty()) {
        throw std::invalid_argument("fromText : grille vide");
    }
    const int rows = static_cast<int>(lines.size());
    const int cols = static_cast<int>(lines[0].size());
    std::unique_ptr<Topology> topo;
    if (toroidal) topo = std::make_unique<ToroidalTopology>();
    Grid grid(rows, cols, std::move(topo));

    for (int r = 0; r < rows; ++r) {
        if (static_cast<int>(lines[static_cast<std::size_t>(r)].size()) != cols) {
            throw std::invalid_argument("fromText : lignes de longueurs differentes");
        }
        for (int c = 0; c < cols; ++c) {
            switch (lines[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)]) {
                case '.': grid.getCell(r, c).setState(DeadState::instance()); break;
                case 'X': grid.getCell(r, c).setState(AliveState::instance()); break;
                case '#': grid.getCell(r, c).setState(ObstacleDeadState::instance()); break;
                case 'O': grid.getCell(r, c).setState(ObstacleAliveState::instance()); break;
                default: throw std::invalid_argument("fromText : caractere inconnu");
            }
        }
    }
    return grid;
}

std::string GameTester::toText(const Grid& grid) {
    std::string out;
    for (int r = 0; r < grid.getRows(); ++r) {
        out += "    ";
        for (int c = 0; c < grid.getCols(); ++c) {
            const Cell& cell = grid.getCell(r, c);
            if (cell.isObstacle()) out += cell.isAlive() ? 'O' : '#';
            else                   out += cell.isAlive() ? 'X' : '.';
        }
        out += '\n';
    }
    return out;
}

// ---------------------------------------------------------------- tests paramétrés

bool GameTester::testGrid(const Grid& initial, const Grid& expected, int iterations,
                          const std::string& name, std::unique_ptr<Rule> rule,
                          std::unique_ptr<GridUpdater> updater) const {
    Game game(initial, std::move(rule), std::move(updater), iterations);
    while (!game.isFinished()) {
        game.step();
    }
    // Si la grille s'est stabilisée avant, elle ne change plus : la comparaison reste valable.
    const bool ok = (game.getGrid() == expected);
    report(ok, name + " (" + std::to_string(iterations) + " iterations)");
    if (!ok) {
        std::cout << "  Attendu :\n" << toText(expected)
                  << "  Obtenu :\n" << toText(game.getGrid());
    }
    return ok;
}

bool GameTester::testGrid(const Grid& initial, const Grid& expected, int iterations,
                          const std::string& name, bool parallel) const {
    std::unique_ptr<GridUpdater> updater;
    if (parallel) updater = std::make_unique<ParallelUpdater>(4);
    else          updater = std::make_unique<SequentialUpdater>();
    return testGrid(initial, expected, iterations, name, std::make_unique<ConwayRule>(),
                    std::move(updater));
}

bool GameTester::testFiles(const std::string& initialPath, const std::string& expectedPath,
                           int iterations) const {
    FileGridReader reader;
    return testGrid(reader.read(initialPath), reader.read(expectedPath), iterations,
                    initialPath + " -> " + expectedPath);
}

// ---------------------------------------------------------------- batterie de tests

bool GameTester::runAll() const {
    std::cout << "=== Tests unitaires du jeu de la vie ===\n";
    int passed = 0;
    int total = 0;
    auto check = [&](bool ok) { ++total; if (ok) ++passed; };

    // --- Règles de base
    const Grid alone = fromText({"...", ".X.", "..."});
    const Grid empty = fromText({"...", "...", "..."});
    check(testGrid(alone, empty, 1, "cellule isolee meurt"));

    const Grid birth  = fromText({"X.X", "...", ".X."});
    const Grid birth1 = fromText({"...", ".X.", "..."});
    check(testGrid(birth, birth1, 1, "naissance avec 3 voisines"));

    const Grid block = fromText({"....", ".XX.", ".XX.", "...."});
    check(testGrid(block, block, 10, "bloc stable"));

    const Grid blinkH = fromText({".....", ".....", ".XXX.", ".....", "....."});
    const Grid blinkV = fromText({".....", "..X..", "..X..", "..X..", "....."});
    check(testGrid(blinkH, blinkV, 1, "blinker apres 1 iteration"));
    check(testGrid(blinkH, blinkH, 2, "blinker apres 2 iterations"));

    // --- Glider
    const std::vector<std::string> gliderText = {".X......", "..X.....", "XXX.....", "........",
                                                 "........", "........", "........", "........"};
    const Grid glider0 = fromText(gliderText);
    const Grid glider4 = fromText({"........", "..X.....", "...X....", ".XXX....",
                                   "........", "........", "........", "........"});
    check(testGrid(glider0, glider4, 4, "glider decale de (1,1)"));

    // --- Grille torique (bonus) : retour au départ après 4 x 8 itérations
    const Grid torus = fromText(gliderText, true);
    check(testGrid(torus, torus, 32, "glider sur grille torique"));

    // --- Obstacles (bonus)
    const Grid obstAlive = fromText({"...", ".O.", "..."});
    check(testGrid(obstAlive, obstAlive, 3, "obstacle vivant immobile"));

    const Grid obstDead  = fromText({"X.X", ".#.", ".X."});
    const Grid obstDead1 = fromText({"...", ".#.", "..."});
    check(testGrid(obstDead, obstDead1, 1, "obstacle mort immobile"));

    // --- Autre règle : HighLife (naissance aussi avec 6 voisines)
    const Grid six  = fromText({"XXX", "...", "XXX"});
    const Grid six1 = fromText({".X.", ".X.", ".X."});
    check(testGrid(six, six1, 1, "HighLife : naissance avec 6 voisines",
                   std::make_unique<HighLifeRule>(), std::make_unique<SequentialUpdater>()));

    // --- Parallèle (bonus)
    check(testGrid(glider0, glider4, 4, "glider en parallele", true));
    {
        std::mt19937 gen(42);
        std::bernoulli_distribution alive(0.35);
        std::vector<std::string> lines(60, std::string(80, '.'));
        for (std::string& line : lines) {
            for (char& ch : line) ch = alive(gen) ? 'X' : '.';
        }
        const Grid initial = fromText(lines, true);
        Game seq(initial, std::make_unique<ConwayRule>(), std::make_unique<SequentialUpdater>(), 50);
        Game par(initial, std::make_unique<ConwayRule>(), std::make_unique<ParallelUpdater>(4), 50);
        while (!seq.isFinished()) seq.step();
        while (!par.isFinished()) par.step();
        check(report(seq.getGrid() == par.getGrid() && seq.getIteration() == par.getIteration(),
                     "parallele = sequentiel (grille aleatoire 60x80, 50 iterations)"));
    }

    // --- Arrêt automatique
    {
        Game game(block, std::make_unique<ConwayRule>(), std::make_unique<SequentialUpdater>(), 100);
        while (!game.isFinished()) game.step();
        check(report(game.isStable() && game.getIteration() == 1,
                     "arret automatique quand la grille n'evolue plus"));
    }

    // --- Fichiers
    {
        const std::filesystem::path dir =
            std::filesystem::temp_directory_path() / "jeu_de_la_vie_tests";
        const std::string path = (dir / "grille.txt").string();
        FileGridWriter().write(glider0, path);
        const bool same = (FileGridReader().read(path) == glider0);
        std::filesystem::remove_all(dir);
        check(report(same, "ecriture puis relecture d'un fichier"));
    }
    {
        const std::filesystem::path path =
            std::filesystem::temp_directory_path() / "jeu_de_la_vie_invalide.txt";
        { std::ofstream f(path); f << "2 2\n0 1\n1 7\n"; }
        bool refused = false;
        try { FileGridReader().read(path.string()); }
        catch (const std::runtime_error&) { refused = true; }
        std::filesystem::remove(path);
        check(report(refused, "fichier invalide refuse"));
    }
    {
        bool refused = false;
        try { FileGridReader().read("fichier_qui_n_existe_pas.txt"); }
        catch (const std::runtime_error&) { refused = true; }
        check(report(refused, "fichier inexistant refuse"));
    }

    std::cout << "=== " << passed << " / " << total << " tests reussis ===\n";
    return passed == total;
}
