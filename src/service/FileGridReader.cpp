#include "FileGridReader.h"
#include "AliveState.h"
#include "DeadState.h"
#include "ObstacleAliveState.h"
#include "ObstacleDeadState.h"
#include <fstream>
#include <stdexcept>
#include <string>
<<<<<<< HEAD
#include <utility>

namespace {
// Associe la valeur lue dans le fichier à l'état de cellule correspondant.
=======

namespace {
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
CellStatePtr stateFromValue(int value) {
    switch (value) {
        case 0: return DeadState::instance();
        case 1: return AliveState::instance();
        case 2: return ObstacleDeadState::instance();
        case 3: return ObstacleAliveState::instance();
        default: return nullptr;
    }
}
<<<<<<< HEAD
}  // namespace

FileGridReader::FileGridReader(std::unique_ptr<Topology> topo) : topology(std::move(topo)) {}

Grid FileGridReader::read(const std::string& path) const {
    std::ifstream in(path);
    if (!in) {
=======
}

Grid FileGridReader::read(const std::string& path, std::unique_ptr<Topology> topology) const {
    std::ifstream file(path);
    if (!file) {
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + path);
    }

    int rows = 0;
    int cols = 0;
<<<<<<< HEAD
    if (!(in >> rows >> cols)) {
        throw std::runtime_error(path + " : premiere ligne invalide (attendu \"lignes colonnes\")");
    }
    if (rows <= 0 || cols <= 0) {
        throw std::runtime_error(path + " : dimensions invalides (" + std::to_string(rows) +
                                 "x" + std::to_string(cols) + ")");
    }

    Grid grid(rows, cols, topology ? topology->clone() : nullptr);
=======
    if (!(file >> rows >> cols)) {
        throw std::runtime_error(path + " : premiere ligne invalide (attendu : \"lignes colonnes\")");
    }
    if (rows <= 0 || cols <= 0) {
        throw std::runtime_error(path + " : dimensions invalides (" +
                                 std::to_string(rows) + "x" + std::to_string(cols) + ")");
    }

    Grid grid(rows, cols, std::move(topology));
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int value = 0;
<<<<<<< HEAD
            if (!(in >> value)) {
                throw std::runtime_error(path + " : valeur manquante ou invalide a la ligne " +
                                         std::to_string(r + 1) + ", colonne " +
                                         std::to_string(c + 1));
=======
            if (!(file >> value)) {
                throw std::runtime_error(path + " : valeur manquante ou invalide en ligne " +
                                         std::to_string(r + 1) + ", colonne " + std::to_string(c + 1));
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
            }
            CellStatePtr state = stateFromValue(value);
            if (!state) {
                throw std::runtime_error(path + " : valeur " + std::to_string(value) +
<<<<<<< HEAD
                                         " interdite a la ligne " + std::to_string(r + 1) +
                                         ", colonne " + std::to_string(c + 1) +
                                         " (attendu 0, 1, 2 ou 3)");
=======
                                         " interdite en ligne " + std::to_string(r + 1) +
                                         ", colonne " + std::to_string(c + 1) + " (0, 1, 2 ou 3)");
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
            }
            grid.getCell(r, c).setState(std::move(state));
        }
    }

    std::string extra;
<<<<<<< HEAD
    if (in >> extra) {
        throw std::runtime_error(path + " : donnees en trop apres la matrice");
=======
    if (file >> extra) {
        throw std::runtime_error(path + " : donnees en trop apres la matrice (\"" + extra + "\")");
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
    }
    return grid;
}
