#ifndef GRIDREADER_H
#define GRIDREADER_H

#include <memory>
#include <string>
#include "Grid.h"
#include "Topology.h"

// Couche SERVICE — interface de lecture d'une grille.
class GridReader {
public:
    virtual ~GridReader() = default;

    // topology == nullptr -> grille bornée
    virtual Grid read(const std::string& path, std::unique_ptr<Topology> topology = nullptr) const = 0;
};

#endif // GRIDREADER_H
