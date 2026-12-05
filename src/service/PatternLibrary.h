#ifndef PATTERNLIBRARY_H
#define PATTERNLIBRARY_H

#include <map>
<<<<<<< HEAD
#include "Pattern.h"
=======
#include <vector>
#include "Pattern.h"

>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)

// Couche SERVICE — PatternLibrary (bonus)
// Associe une touche clavier à un motif pré-programmé.
// Touches par défaut :
//   g = glider, b = blinker, c = block (carré), t = toad, l = LWSS (vaisseau)
class PatternLibrary {
public:
<<<<<<< HEAD
    PatternLibrary();   // remplit la bibliothèque avec les motifs par défaut

    void add(char key, Pattern pattern);   // ajoute ou remplace un motif
    bool has(char key) const;
    const Pattern& get(char key) const;    // lève std::out_of_range si absent
    const std::map<char, Pattern>& getAll() const;
=======
    PatternLibrary();                         

    void add(char key, const Pattern& pattern);
    bool has(char key) const;
    const Pattern& get(char key) const;       
    std::vector<char> keys() const;
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)

private:
    std::map<char, Pattern> patterns;
};

#endif 
