# Jeu de la vie (C++17, SFML 3)

Automate cellulaire de Conway, avec un mode console et un mode graphique.
Les extensions bonus ne sont pas implémentées.

## Environnement et compilation

Linux (Ubuntu / Debian / WSL) :

```bash
sudo apt-get install g++ make libsfml-dev
make            # construit ./jeu_de_la_vie (console + graphique)
make test       # construit et lance les tests unitaires
make clean      # supprime les programmes compilés
```

Le code graphique utilise l'API de SFML 3 : il ne compile pas avec SFML 2.
Les tests unitaires n'utilisent pas SFML : `make test` fonctionne même sans elle.

## Utilisation

```bash
./jeu_de_la_vie exemples/planeur.txt                          # console, 100 itérations max
./jeu_de_la_vie exemples/planeur.txt --iterations 20
./jeu_de_la_vie exemples/clignotant.txt --graphique --delai 300
./jeu_de_la_vie exemples/planeur.txt --verifier attendu.txt --iterations 4
```

- **Console** : chaque itération est écrite dans `<fichier>_out/iteration_NNNN.txt`, à côté du
  fichier d'entrée. Les fichiers `iteration_*.txt` d'une exécution précédente sont supprimés.
- **Fin de simulation** : la grille n'évolue plus, ou le nombre maximal d'itérations est atteint.
  Un oscillateur (clignotant) évolue toujours : il s'arrête à la limite.
- **Graphique** : Haut = plus rapide, Bas = plus lent (10 à 5000 ms), Espace = pause,
  Échap = quitter. L'itération et le délai sont affichés dans le titre.
- **Vérification** : code de retour 0 si la grille est conforme, 1 sinon, 2 en cas d'erreur.
- **Bords** : la grille est fermée (pas de voisins au-delà du bord).

## Organisation des fichiers

```
include/       déclarations des classes (.hpp)
src/           implémentation des classes (.cpp)
tests/         tests unitaires
exemples/      grilles de départ
docs/          diagrammes de conception
main.cpp       point d'entrée du programme
Makefile       compilation
```

## Architecture : les trois couches

| Couche | Rôle | Classes |
|---|---|---|
| **Composant** | Les éléments du jeu et leur état | `EtatCellule`, `EtatVivant`, `EtatMort`, `Cellule`, `Grille` |
| **Service** | La logique et les échanges avec les fichiers | `Jeu`, `LecteurGrille`, `EcrivainGrille`, `Options` |
| **Interface** | Les contrats et tout ce qui est visible par l'utilisateur | `Regle`, `RegleConway`, `ModeExecution`, `ModeConsole`, `ModeGraphique`, `VueGrille` |

Le test unitaire s'appuie sur la fonction
`verifierGrille(initiale, attendue, iterations, regle)`.

Les diagrammes de classes, de séquence et d'activité sont dans
[docs/diagrammes.md](docs/diagrammes.md).

## Principes SOLID

- **Responsabilité unique** : le calcul, la lecture, l'écriture et l'affichage sont dans des
  classes distinctes.
- **Ouvert / fermé** : une nouvelle règle dérive de `Regle`, sans modifier `Grille` ni `Jeu`.
  Un nouveau mode dérive de `ModeExecution` ; seule la fonction `creerMode` de `main.cpp` change.
- **Substitution de Liskov** : `Cellule` utilise n'importe quel `EtatCellule` sans connaître son
  type concret.
- **Ségrégation des interfaces** : les interfaces sont petites (une ou deux méthodes).
- **Inversion des dépendances** : `Jeu` reçoit une `Regle` abstraite ; la logique métier ne
  dépend pas de SFML.

## Choix techniques

- **Mise à jour en deux phases** (`preparer` puis `appliquer`) : toute la génération est calculée
  à partir du même état de la grille. Sans cela, une cellule déjà modifiée fausserait le calcul
  de sa voisine.
- **Instances d'état partagées** : `EtatVivant` et `EtatMort` n'ont aucune donnée, donc une seule
  instance de chaque suffit pour toute la grille. Chaque cellule ne garde que deux pointeurs.
- **Robustesse** : le format d'entrée est contrôlé (dimensions, nombre de valeurs, valeurs 0 ou 1)
  et la grille est limitée à 25 000 000 cellules. Les erreurs sont signalées par des exceptions,
  rattrapées dans `main`.
