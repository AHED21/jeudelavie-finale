# Jeu de la vie (C++17, SFML 2.x)

Automate cellulaire de Conway, avec un mode console et un mode graphique. Les extensions bonus ne sont pas implémentées.

## Environnement et compilation

Linux (Ubuntu / Debian / WSL) :

```bash
sudo apt-get install g++ make libsfml-dev
make            # programme complet : ./jeu_de_la_vie
make test       # tests unitaires
make console    # version sans SFML : ./jeu_de_la_vie_console
```

Avec CMake (SFML 2.x est détectée si elle est installée) :

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

SFML 3 a une API différente et n'est pas prise en charge.

## Utilisation

```bash
./jeu_de_la_vie exemples/planeur.txt                          # console, 100 itérations max
./jeu_de_la_vie exemples/planeur.txt --iterations 20
./jeu_de_la_vie exemples/clignotant.txt --graphique --delai 300
./jeu_de_la_vie depart.txt --verifier attendu.txt --iterations 4
```

- **Console** : chaque itération est écrite dans `<fichier>_out/iteration_NNNN.txt`, à côté du fichier d'entrée. Les fichiers `iteration_*.txt` d'une exécution précédente sont supprimés.
- **Fin de simulation** : la grille n'évolue plus, ou le nombre maximal d'itérations est atteint. Un oscillateur (clignotant) évolue toujours : il s'arrête à la limite.
- **Graphique** : Haut = plus rapide, Bas = plus lent (10 à 5000 ms), Espace = pause, Échap = quitter. L'itération et le délai sont affichés dans le titre. La fenêtre reste ouverte à la fin.
- **Vérification** : code de retour 0 si la grille est conforme, 1 sinon, 2 en cas d'erreur.
- **Bords** : la grille est fermée (pas de voisins au-delà du bord).

## Architecture

| Responsabilité | Classes |
|---|---|
| État d'une cellule (polymorphisme) | `EtatCellule`, `EtatVivant`, `EtatMort` |
| Règles d'évolution | `Regle`, `RegleConway` |
| Modèle | `Cellule`, `Grille`, `Jeu` |
| Fichiers | `LecteurGrille`, `EcrivainGrille` |
| Exécution | `ModeExecution`, `ModeConsole`, `ModeGraphique` |
| Affichage SFML | `VueGrille` |
| Ligne de commande | `Options` |
| Test paramétré | `verifierGrille(initiale, attendue, iterations, regle)` |

Les diagrammes de classes, de séquence et d'activité sont dans [docs/diagrammes.md](docs/diagrammes.md).

## Principes SOLID

- **Responsabilité unique** : le calcul, la lecture, l'écriture et l'affichage sont dans des classes distinctes.
- **Ouvert / fermé** : une nouvelle règle dérive de `Regle`, sans modifier `Grille` ni `Jeu` (démontré par `RegleExtinction` dans les tests). Un nouveau mode dérive de `ModeExecution` ; seule la fonction de création dans `main.cpp` change.
- **Substitution de Liskov** : `Cellule` utilise n'importe quel `EtatCellule` sans connaître son type concret.
- **Ségrégation des interfaces** : les interfaces sont petites (une ou deux méthodes d'action).
- **Inversion des dépendances** : `Jeu` reçoit une `Regle` abstraite ; la logique métier ne dépend pas de SFML.

## Choix techniques

- **Mise à jour en deux phases** (`preparer` puis `appliquer`) : toute la génération est calculée à partir du même état.
- **Instances d'état partagées** : chaque cellule ne contient que deux pointeurs, sans allocation à chaque changement d'état. Les états sont sans données.
- **Efficacité** : cellules contiguës dans un `std::vector`, coût linéaire en nombre de cellules par génération, un seul appel de dessin SFML.
- **Robustesse** : le format d'entrée est contrôlé (dimensions, nombre de valeurs, valeurs 0 ou 1) et la grille est limitée à 25 millions de cellules.
