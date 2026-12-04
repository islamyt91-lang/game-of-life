#ifndef GRIDWRITER_H
#define GRIDWRITER_H

#include <string>
#include "Grid.h"

// Couche SERVICE — GridWriter
// Interface d'écriture d'une grille.
class GridWriter {
public:
    virtual ~GridWriter() = default;

    virtual void write(const Grid& grid, const std::string& path) const = 0;
};

#endif // GRIDWRITER_H
