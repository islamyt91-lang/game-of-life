# Jeu de la vie — Projet POO C++

## Lancement
```
./jeu_de_la_vie examples/glider.txt
```

## state 

- day : 30/11/2026
    done with composant couche ( islam part ).
- day : 04/12/2026
    done with service couche ( anes part ).

## Architecture (3 couches)
- `src/interface/` : Application, Config, Mode, View, ConsoleView, SfmlView
- `src/service/`   : Game, Rule (+ ConwayRule, HighLifeRule), GridUpdater (+ Sequential, Parallel),
                     GridReader/FileGridReader, GridWriter/FileGridWriter, PatternLibrary, GameTester
- `src/composant/` : Grid, Cell, CellState (+ Alive, Dead, ObstacleAlive, ObstacleDead),
                     Topology (+ Bounded, Toroidal), Position, Pattern

Dépendances : composant → service → interface (jamais l'inverse).
