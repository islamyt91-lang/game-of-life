#ifndef GRIDREADER_H
#define GRIDREADER_H

<<<<<<< HEAD
#include <string>
#include "Grid.h"
=======
#include <memory>
#include <string>
#include "Grid.h"
#include "Topology.h"
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)

// Couche SERVICE — GridReader
// Interface de lecture d'une grille (fichier, réseau, chaîne... peu importe).
class GridReader {
public:
    virtual ~GridReader() = default;

<<<<<<< HEAD
    virtual Grid read(const std::string& path) const = 0;
=======
    virtual Grid read(const std::string& path, std::unique_ptr<Topology> topology = nullptr) const = 0;
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
};

#endif 
