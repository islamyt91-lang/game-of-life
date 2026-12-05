#ifndef FILEGRIDWRITER_H
#define FILEGRIDWRITER_H

#include "GridWriter.h"

<<<<<<< HEAD
// Couche SERVICE — FileGridWriter
// Écrit une grille dans un fichier, même format que l'entrée ("rows cols" puis 0/1).
// Crée le dossier parent s'il n'existe pas (ex. "glider_out/").
=======

>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
class FileGridWriter : public GridWriter {
public:
    void write(const Grid& grid, const std::string& path) const override;
};

#endif 
