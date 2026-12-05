# Jeu de la vie — Projet POO C++

## Suivi du projet

- day : 30/11/2026
    done with composant couche ( islam part ).
- day : 04/12/2026
    done with service couche ( anes part ).
- day : 05/12/2026
    interface console + SFML, service aligne, tests, exemples.

## Installation et compilation
```
sudo apt-get install libsfml-dev   # SFML 3
make            # programme principal  -> ./jeu_de_la_vie
make tests      # tests unitaires      -> ./run_tests  (sans SFML)
```

## Lancement
```
./jeu_de_la_vie examples/glider.txt                 # mode graphique (par défaut)
./jeu_de_la_vie examples/glider.txt -c -n 20        # mode console, 20 itérations
./jeu_de_la_vie examples/glider.txt -t -p           # grille torique + calcul parallèle
./jeu_de_la_vie --test                              # tests unitaires
./jeu_de_la_vie --help
```
Mode console : les itérations sont écrites dans `<dossier_du_fichier>/<nom>_out/iteration_K.txt`
(`iteration_0.txt` = état initial).

## Commandes du mode graphique
| Touche | Action |
|---|---|
| Espace | pause / reprise |
| Haut ou + / Bas ou - | accélérer / ralentir |
| N | une itération (en pause) |
| G B T L R K | poser un motif sous la souris (glider, blinker, toad, vaisseau, R-pentomino, bloc) |
| Échap | quitter |

## Format du fichier d'entrée
Première ligne : `lignes colonnes`, puis la matrice.
`0` morte, `1` vivante, `2` obstacle mort, `3` obstacle vivant (bonus).

## Architecture (3 couches)
- `src/interface/` : Application, Config, Mode, View, ConsoleView, SfmlView
- `src/service/`   : Game, Rule (+ ConwayRule, HighLifeRule), GridUpdater (+ Sequential, Parallel),
                     GridReader/FileGridReader, GridWriter/FileGridWriter, PatternLibrary, GameTester
- `src/composant/` : Grid, Cell, CellState (+ Alive, Dead, ObstacleAlive, ObstacleDead),
                     Topology (+ Bounded, Toroidal), Position, Pattern

Dépendances : l'interface utilise le service, qui utilise les composants (jamais l'inverse).