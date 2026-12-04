#ifndef FILEGRIDREADER_H
#define FILEGRIDREADER_H

#include <memory>
#include "GridReader.h"
#include "Topology.h"

// Couche SERVICE — FileGridReader
// Lit le fichier d'entrée : "rows cols" puis une matrice rows x cols.
// Valeurs acceptées :
//   0 = morte, 1 = vivante,
//   2 = obstacle mort, 3 = obstacle vivant (extension bonus).
// Lève std::runtime_error avec un message clair si le fichier est invalide.
class FileGridReader : public GridReader {
public:
    // topology : topologie donnée à chaque grille lue (nullptr = bornée).
    explicit FileGridReader(std::unique_ptr<Topology> topology = nullptr);

    Grid read(const std::string& path) const override;

private:
    std::unique_ptr<Topology> topology;
};

#endif // FILEGRIDREADER_H
