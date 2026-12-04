# Diagrammes du projet

## Diagramme de classes

```mermaid
classDiagram
    namespace Composant {
        class EtatCellule {
            <<abstraite>>
            +estVivant()* bool
            +suivant(Regle regle, int voisinsVivants)* EtatCellule
        }
        class EtatVivant {
            +instance()$ EtatVivant
            +estVivant() bool
            +suivant(Regle regle, int voisinsVivants) EtatCellule
        }
        class EtatMort {
            +instance()$ EtatMort
            +estVivant() bool
            +suivant(Regle regle, int voisinsVivants) EtatCellule
        }
        class Cellule {
            -EtatCellule* etat_
            -EtatCellule* prochain_
            +estVivante() bool
            +definirVivante(bool vivante) void
            +preparer(Regle regle, int voisinsVivants) void
            +appliquer() bool
        }
        class Grille {
            -size_t lignes_
            -size_t colonnes_
            -vector~Cellule~ cellules_
            +estVivante(size_t ligne, size_t colonne) bool
            +definir(size_t ligne, size_t colonne, bool vivante) void
            +voisinsVivants(size_t ligne, size_t colonne) int
            +evoluer(Regle regle) bool
        }
    }

    namespace Interface {
        class Regle {
            <<abstraite>>
            +survit(int voisinsVivants)* bool
            +nait(int voisinsVivants)* bool
        }
        class RegleConway {
            +survit(int voisinsVivants) bool
            +nait(int voisinsVivants) bool
        }
        class ModeExecution {
            <<abstraite>>
            +executer(Jeu jeu)* void
        }
        class ModeConsole {
            -path dossier_
            -size_t iterationsMax_
            -EcrivainGrille ecrivain_
            +executer(Jeu jeu) void
            +dossierPour(path fichierEntree)$ path
        }
        class ModeGraphique {
            -milliseconds delai_
            -size_t iterationsMax_
            -bool enPause_
            +executer(Jeu jeu) void
        }
        class VueGrille {
            +actualiser(Grille grille, float marge) void
        }
    }

    namespace Service {
        class Jeu {
            -Grille grille_
            -unique_ptr~Regle~ regle_
            -size_t iteration_
            -bool stable_
            +avancer() bool
            +grille() Grille
            +iteration() size_t
            +estStable() bool
        }
        class LecteurGrille {
            +lire(istream flux) Grille
            +lireFichier(path chemin) Grille
        }
        class EcrivainGrille {
            +ecrire(ostream flux, Grille grille) void
            +ecrireFichier(path chemin, Grille grille) void
        }
        class Options {
            +Mode mode
            +path fichierEntree
            +path fichierAttendu
            +size_t iterations
            +milliseconds delai
            +analyser(vector~string~ arguments)$ Options
            +aide()$ string
        }
    }

    EtatCellule <|-- EtatVivant
    EtatCellule <|-- EtatMort
    Regle <|-- RegleConway
    ModeExecution <|-- ModeConsole
    ModeExecution <|-- ModeGraphique

    Cellule --> EtatCellule : etat_ et prochain_ (pointeurs non possedes)
    Grille "1" *-- "many" Cellule
    Jeu "1" *-- "1" Grille
    Jeu "1" *-- "1" Regle
    ModeConsole "1" *-- "1" EcrivainGrille

    EtatCellule ..> Regle : interroge
    ModeConsole ..> Jeu : executer
    ModeGraphique ..> Jeu : executer
    ModeGraphique ..> VueGrille : dessine avec
    VueGrille ..> Grille : lit
    LecteurGrille ..> Grille : construit
    EcrivainGrille ..> Grille : ecrit
```

## Diagramme de séquence (mode console)

```mermaid
sequenceDiagram
    actor U as Utilisateur
    participant M as main
    participant O as Options
    participant L as LecteurGrille
    participant J as Jeu
    participant MC as ModeConsole
    participant G as Grille
    participant C as Cellule
    participant E as EtatCellule
    participant R as Regle
    participant W as EcrivainGrille

    U->>M: lance le programme (fichier, options)
    M->>O: analyser(arguments)
    O-->>M: options
    M->>L: lireFichier(chemin)
    L-->>M: Grille
    M->>J: Jeu(grille, RegleConway)
    M->>MC: executer(jeu)
    loop tant que iteration < iterationsMax et avancer() vaut true
        MC->>J: avancer()
        J->>G: evoluer(regle)
        loop chaque cellule (phase 1 : preparer)
            G->>G: compterVoisins(ligne, colonne)
            G->>C: preparer(regle, voisinsVivants)
            C->>E: suivant(regle, voisinsVivants)
            E->>R: survit(v) ou nait(v)
            R-->>E: bool
            E-->>C: prochain etat
        end
        loop chaque cellule (phase 2 : appliquer)
            G->>C: appliquer()
        end
        G-->>J: true si au moins une cellule a change
        J-->>MC: true (ou false si l'automate est stable)
        MC->>W: ecrireFichier(iteration_NNNN.txt, grille)
    end
    MC-->>U: message de fin et dossier de resultats
```

## Diagramme d'activité

```mermaid
flowchart TD
    A([Debut]) --> B[Analyser les arguments - Options]
    B --> C{Arguments valides ?}
    C -- non --> X[Afficher l'erreur et l'aide, code 2]
    X --> Z([Fin])
    C -- oui --> D{Mode aide ?}
    D -- oui --> Y[Afficher l'aide]
    Y --> Z
    D -- non --> E[Lire le fichier - LecteurGrille]
    E --> F{Fichier et format valides ?}
    F -- non --> X2[Afficher l'erreur, code 2]
    X2 --> Z
    F -- oui --> G{Mode verification ?}
    G -- oui --> V[Lire la grille attendue puis faire evoluer n fois]
    V --> W{Grille egale a l'attendue ?}
    W -- oui --> OK[Afficher OK]
    OK --> Z
    W -- non --> KO[Afficher ECHEC, code 1]
    KO --> Z
    G -- non --> H[Creer Jeu avec RegleConway]
    H --> I{Mode graphique ?}
    I -- oui --> J[Ouvrir la fenetre SFML - ModeGraphique]
    I -- non --> K[Creer le dossier nom_out - ModeConsole]
    J --> L
    K --> L
    L[Jeu avance d'une generation] --> M{La grille a change ?}
    M -- non --> S[Automate stable]
    M -- oui --> N[Ecrire iteration_NNNN.txt ou dessiner la grille]
    N --> P{Nombre max d'iterations atteint ?}
    P -- non --> L
    P -- oui --> T[Fin de simulation]
    S --> Z
    T --> Z
```
