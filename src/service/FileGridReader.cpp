#include "FileGridReader.h"
#include "AliveState.h"
#include "DeadState.h"
#include "ObstacleAliveState.h"
#include "ObstacleDeadState.h"
#include <fstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace {
// Associe la valeur lue dans le fichier à l'état de cellule correspondant.
CellStatePtr stateFromValue(int value) {
    switch (value) {
        case 0: return DeadState::instance();
        case 1: return AliveState::instance();
        case 2: return ObstacleDeadState::instance();
        case 3: return ObstacleAliveState::instance();
        default: return nullptr;
    }
}
}  // namespace

FileGridReader::FileGridReader(std::unique_ptr<Topology> topo) : topology(std::move(topo)) {}

Grid FileGridReader::read(const std::string& path) const {
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + path);
    }

    int rows = 0;
    int cols = 0;
    if (!(in >> rows >> cols)) {
        throw std::runtime_error(path + " : premiere ligne invalide (attendu \"lignes colonnes\")");
    }
    if (rows <= 0 || cols <= 0) {
        throw std::runtime_error(path + " : dimensions invalides (" + std::to_string(rows) +
                                 "x" + std::to_string(cols) + ")");
    }

    Grid grid(rows, cols, topology ? topology->clone() : nullptr);

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int value = 0;
            if (!(in >> value)) {
                throw std::runtime_error(path + " : valeur manquante ou invalide a la ligne " +
                                         std::to_string(r + 1) + ", colonne " +
                                         std::to_string(c + 1));
            }
            CellStatePtr state = stateFromValue(value);
            if (!state) {
                throw std::runtime_error(path + " : valeur " + std::to_string(value) +
                                         " interdite a la ligne " + std::to_string(r + 1) +
                                         ", colonne " + std::to_string(c + 1) +
                                         " (attendu 0, 1, 2 ou 3)");
            }
            grid.getCell(r, c).setState(std::move(state));
        }
    }

    std::string extra;
    if (in >> extra) {
        throw std::runtime_error(path + " : donnees en trop apres la matrice");
    }
    return grid;
}
