#ifndef FILEGRIDREADER_H
#define FILEGRIDREADER_H

#include "GridReader.h"

// Couche SERVICE — lit le fichier d'entrée :
//   ligne 1 : "lignes colonnes"
//   ensuite : la matrice, une valeur par cellule
//     0 = morte, 1 = vivante, 2 = obstacle mort, 3 = obstacle vivant (bonus)
// Lève std::runtime_error si le fichier est absent ou mal formé.
class FileGridReader : public GridReader {
public:
    Grid read(const std::string& path, std::unique_ptr<Topology> topology = nullptr) const override;
};

#endif // FILEGRIDREADER_H
