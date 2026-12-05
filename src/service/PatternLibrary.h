#ifndef PATTERNLIBRARY_H
#define PATTERNLIBRARY_H

#include <map>
#include <vector>
#include "Pattern.h"

// Couche SERVICE — associe une touche du clavier à un motif pré-programmé.
// Motifs fournis : G glider, B blinker, T toad, L vaisseau (LWSS), R R-pentomino, K bloc.
class PatternLibrary {
public:
    PatternLibrary();                         // charge les motifs par défaut

    void add(char key, const Pattern& pattern);
    bool has(char key) const;
    const Pattern& get(char key) const;       // lève std::out_of_range si absent
    std::vector<char> keys() const;

private:
    std::map<char, Pattern> patterns;
};

#endif // PATTERNLIBRARY_H
