#include "FileGridWriter.h"
#include <filesystem>
#include <fstream>
#include <stdexcept>

void FileGridWriter::write(const Grid& grid, const std::string& path) const {
    const std::filesystem::path parent = std::filesystem::path(path).parent_path();
    if (!parent.empty()) {
<<<<<<< HEAD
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
=======
        std::filesystem::create_directories(parent);          
    }

    std::ofstream file(path);
    if (!file) {
        throw std::runtime_error("Impossible d'ecrire le fichier : " + path);
    }

    file << grid.getRows() << ' ' << grid.getCols() << '\n';
    for (int r = 0; r < grid.getRows(); ++r) {
        for (int c = 0; c < grid.getCols(); ++c) {
            if (c > 0) file << ' ';
            file << grid.getCell(r, c).getState().symbol();   
        }
        file << '\n';
    }

    if (!file) {
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
        throw std::runtime_error("Erreur pendant l'ecriture de : " + path);
    }
}
