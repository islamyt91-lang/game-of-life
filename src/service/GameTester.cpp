#include "GameTester.h"
#include "AliveState.h"
#include "DeadState.h"
#include "ObstacleAliveState.h"
#include "ObstacleDeadState.h"
#include "ToroidalTopology.h"
#include "ConwayRule.h"
#include "HighLifeRule.h"
#include "SequentialUpdater.h"
#include "ParallelUpdater.h"
#include "Game.h"
#include "FileGridReader.h"
#include "FileGridWriter.h"
#include <exception>
#include <filesystem>
#include <fstream>
#include <functional>
#include <random>
#include <stdexcept>
#include <utility>

Grid GameTester::makeGrid(const std::vector<std::string>& lines, bool toroidal) {
    if (lines.empty() || lines.front().empty()) {
        throw std::invalid_argument("makeGrid : grille vide");
    }
    const int rows = static_cast<int>(lines.size());
    const int cols = static_cast<int>(lines.front().size());
    Grid grid(rows, cols, toroidal ? std::make_unique<ToroidalTopology>() : nullptr);

    for (int r = 0; r < rows; ++r) {
        if (static_cast<int>(lines[static_cast<std::size_t>(r)].size()) != cols) {
            throw std::invalid_argument("makeGrid : lignes de longueurs differentes");
        }
        for (int c = 0; c < cols; ++c) {
            switch (lines[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)]) {
                case '0': break;  // morte par défaut
                case '1': grid.getCell(r, c).setState(AliveState::instance()); break;
                case '2': grid.getCell(r, c).setState(ObstacleDeadState::instance()); break;
                case '3': grid.getCell(r, c).setState(ObstacleAliveState::instance()); break;
                default: throw std::invalid_argument("makeGrid : caractere inconnu");
            }
        }
    }
    return grid;
}

bool GameTester::testGrid(const Grid& initial, const Grid& expected, int iterations) const {
    return testGrid(initial, expected, iterations,
                    std::make_unique<ConwayRule>(), std::make_unique<SequentialUpdater>());
}

bool GameTester::testGrid(const Grid& initial, const Grid& expected, int iterations,
                          std::unique_ptr<Rule> rule,
                          std::unique_ptr<GridUpdater> updater) const {
    Game game(initial, std::move(rule), std::move(updater), iterations);
    while (!game.isFinished()) {
        game.step();
    }
    // Si la grille s'est stabilisée avant, elle ne changera plus : la comparaison reste valable.
    return game.getGrid() == expected;
}

bool GameTester::runAll(std::ostream& out) const {
    int passed = 0;
    int total = 0;

    auto check = [&](const std::string& name, const std::function<bool()>& test) {
        ++total;
        bool ok = false;
        try {
            ok = test();
        } catch (const std::exception& e) {
            out << "  (exception : " << e.what() << ")\n";
        }
        if (ok) ++passed;
        out << (ok ? "[OK]    " : "[ECHEC] ") << name << '\n';
    };

    check("Cellule seule : meurt en 1 iteration", [&] {
        return testGrid(makeGrid({"000", "010", "000"}),
                        makeGrid({"000", "000", "000"}), 1);
    });

    check("Bloc : stable", [&] {
        const Grid block = makeGrid({"0000", "0110", "0110", "0000"});
        return testGrid(block, block, 10);
    });

    check("Blinker : vertical apres 1 iteration", [&] {
        return testGrid(makeGrid({"00000", "00000", "01110", "00000", "00000"}),
                        makeGrid({"00000", "00100", "00100", "00100", "00000"}), 1);
    });

    check("Blinker : revient a l'etat initial apres 2 iterations", [&] {
        const Grid blinker = makeGrid({"00000", "00000", "01110", "00000", "00000"});
        return testGrid(blinker, blinker, 2);
    });

    check("Glider : decale de (1,1) apres 4 iterations", [&] {
        return testGrid(makeGrid({"010000", "001000", "111000", "000000", "000000", "000000"}),
                        makeGrid({"000000", "001000", "000100", "011100", "000000", "000000"}), 4);
    });

    check("Grille torique : le glider revient a sa place apres 20 iterations (5x5)", [&] {
        const Grid glider = makeGrid({"01000", "00100", "11100", "00000", "00000"}, true);
        return testGrid(glider, glider, 20);
    });

    check("Obstacle vivant : reste vivant meme isole", [&] {
        const Grid g = makeGrid({"000", "030", "000"});
        return testGrid(g, g, 5);
    });

    check("Obstacle mort : ne nait pas avec 3 voisines", [&] {
        // Sans obstacle, la case centrale naitrait. Les 3 cellules en ligne oscillent.
        Game game(makeGrid({"111", "020", "000"}), std::make_unique<ConwayRule>(),
                  std::make_unique<SequentialUpdater>(), 1);
        game.step();
        return game.getGrid().getCell(1, 1).isObstacle() &&
               !game.getGrid().getCell(1, 1).isAlive();
    });

    check("HighLife : une cellule morte nait avec 6 voisines", [&] {
        Game game(makeGrid({"111", "000", "111"}), std::make_unique<HighLifeRule>(),
                  std::make_unique<SequentialUpdater>(), 1);
        game.step();
        return game.getGrid().getCell(1, 1).isAlive();
    });

    check("Parallele = sequentiel sur une grille aleatoire 60x80, 50 iterations", [&] {
        std::mt19937 gen(42);
        std::bernoulli_distribution alive(0.35);
        std::vector<std::string> lines(60, std::string(80, '0'));
        for (std::string& line : lines) {
            for (char& ch : line) ch = alive(gen) ? '1' : '0';
        }
        const Grid initial = makeGrid(lines, true);

        Game seq(initial, std::make_unique<ConwayRule>(), std::make_unique<SequentialUpdater>(), 50);
        Game par(initial, std::make_unique<ConwayRule>(), std::make_unique<ParallelUpdater>(4), 50);
        while (!seq.isFinished()) seq.step();
        while (!par.isFinished()) par.step();
        return seq.getGrid() == par.getGrid() && seq.getIteration() == par.getIteration();
    });

    check("Arret automatique quand la grille n'evolue plus", [&] {
        Game game(makeGrid({"0000", "0110", "0110", "0000"}), std::make_unique<ConwayRule>(),
                  std::make_unique<SequentialUpdater>(), 100);
        while (!game.isFinished()) game.step();
        return game.isStable() && game.getIteration() == 1;
    });

    check("Ecriture puis relecture d'un fichier : grille identique", [&] {
        const std::filesystem::path dir =
            std::filesystem::temp_directory_path() / "jeu_de_la_vie_tests_out";
        const std::string path = (dir / "grille.txt").string();
        const Grid g = makeGrid({"0100", "0010", "1110"});
        FileGridWriter().write(g, path);
        const Grid relue = FileGridReader().read(path);
        std::filesystem::remove_all(dir);
        return relue == g;
    });

    check("Lecture : un fichier invalide est refuse", [&] {
        const std::filesystem::path path =
            std::filesystem::temp_directory_path() / "jeu_de_la_vie_invalide.txt";
        { std::ofstream f(path); f << "2 2\n0 1\n1 7\n"; }
        bool refused = false;
        try {
            FileGridReader().read(path.string());
        } catch (const std::runtime_error&) {
            refused = true;
        }
        std::filesystem::remove(path);
        return refused;
    });

    check("Lecture : fichier inexistant refuse", [&] {
        try {
            FileGridReader().read("fichier_qui_n_existe_pas.txt");
        } catch (const std::runtime_error&) {
            return true;
        }
        return false;
    });

    out << '\n' << passed << '/' << total << " tests reussis\n";
    return passed == total;
}
