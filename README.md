# Jeu de la vie — Projet POO C++

## Lancement
```
./jeu_de_la_vie examples/glider.txt
```

## state 

- day : 30/11/2026 
    done with interface couche ( islam part ).

## Architecture (3 couches)
- `src/interface/` : Application, Config, Mode, View, ConsoleView, SfmlView
- `src/service/`   : Game, Rule (+ ConwayRule, HighLifeRule), GridUpdater (+ Sequential, Parallel),
                     GridReader/FileGridReader, GridWriter/FileGridWriter, PatternLibrary, GameTester
- `src/composant/` : Grid, Cell, CellState (+ Alive, Dead, ObstacleAlive, ObstacleDead),
                     Topology (+ Bounded, Toroidal), Position, Pattern

Dépendances : interface → service → composant (jamais l'inverse).
