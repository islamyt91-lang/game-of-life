#ifndef GRIDREADER_H
#define GRIDREADER_H

#include <string>
#include "Grid.h"

// Couche SERVICE — GridReader
// Interface de lecture d'une grille (fichier, réseau, chaîne... peu importe).
class GridReader {
public:
    virtual ~GridReader() = default;

    virtual Grid read(const std::string& path) const = 0;
};

#endif // GRIDREADER_H
