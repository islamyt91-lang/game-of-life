#include "FileGridWriter.h"
#include <filesystem>
#include <fstream>
#include <stdexcept>

void FileGridWriter::write(const Grid& grid, const std::string& path) const {
    const std::filesystem::path parent = std::filesystem::path(path).parent_path();
    if (!parent.empty()) {
        std::filesystem::create_directories(parent);          // crée "<nom>_out/" si besoin
    }

    std::ofstream file(path);
    if (!file) {
        throw std::runtime_error("Impossible d'ecrire le fichier : " + path);
    }

    file << grid.getRows() << ' ' << grid.getCols() << '\n';
    for (int r = 0; r < grid.getRows(); ++r) {
        for (int c = 0; c < grid.getCols(); ++c) {
            if (c > 0) file << ' ';
            file << grid.getCell(r, c).getState().symbol();   // polymorphisme : '1' ou '0'
        }
        file << '\n';
    }

    if (!file) {
        throw std::runtime_error("Erreur pendant l'ecriture de : " + path);
    }
}
