#include "FileGridWriter.h"
#include <filesystem>
#include <fstream>
#include <stdexcept>

void FileGridWriter::write(const Grid& grid, const std::string& path) const {
    const std::filesystem::path parent = std::filesystem::path(path).parent_path();
    if (!parent.empty()) {
        std::filesystem::create_directories(parent);
    }

    std::ofstream out(path);
    if (!out) {
        throw std::runtime_error("Impossible d'ecrire le fichier : " + path);
    }

    out << grid.getRows() << ' ' << grid.getCols() << '\n';
    for (int r = 0; r < grid.getRows(); ++r) {
        for (int c = 0; c < grid.getCols(); ++c) {
            if (c > 0) out << ' ';
            out << grid.getCell(r, c).getState().symbol();
        }
        out << '\n';
    }

    if (!out) {
        throw std::runtime_error("Erreur pendant l'ecriture de : " + path);
    }
}
