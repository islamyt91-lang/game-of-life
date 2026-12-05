#ifndef SFMLVIEW_H
#define SFMLVIEW_H

#include "View.h"
#include "PatternLibrary.h"

namespace sf { class RenderWindow; }

// Couche INTERFACE — mode graphique (SFML 3).
// Commandes :
//   Espace      pause / reprise
//   Haut / +    accélère      Bas / -    ralentit
//   N           une itération (en pause)
//   G B T L R K pose un motif sous la souris
//   Echap       quitter
class SfmlView : public View {
public:
    SfmlView(int cellSize, int delayMs);

    void run(Game& game) override;

private:
    int cellSize;
    int delayMs;
    bool paused = false;
    PatternLibrary patterns;

    void handleEvents(sf::RenderWindow& window, Game& game);
    void render(sf::RenderWindow& window, const Grid& grid) const;
    void updateTitle(sf::RenderWindow& window, const Game& game) const;
};

#endif 
