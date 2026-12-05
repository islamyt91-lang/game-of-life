#ifndef FILEGRIDWRITER_H
#define FILEGRIDWRITER_H

#include "GridWriter.h"

// Couche SERVICE — écrit une grille au même format que le fichier d'entrée
// ("lignes colonnes" puis la matrice de 0 / 1).
// Crée le dossier parent s'il n'existe pas (ex. "glider_out/").
class FileGridWriter : public GridWriter {
public:
    void write(const Grid& grid, const std::string& path) const override;
};

#endif // FILEGRIDWRITER_H
