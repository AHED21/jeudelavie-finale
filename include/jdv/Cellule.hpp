#pragma once

#include "jdv/EtatCellule.hpp"

namespace jdv {

// Une cellule évolue en deux temps, pour que toutes les cellules d'une
// génération soient calculées à partir du même état de la grille.
class Cellule {
public:
    explicit Cellule(bool vivante = false);

    bool estVivante() const { return etat_->estVivant(); }
    void definirVivante(bool vivante);

    // 1) calcule le prochain état sans modifier l'état courant
    void preparer(const Regle& regle, int voisinsVivants);
    // 2) applique le prochain état ; retourne true si l'état a changé
    bool appliquer();

private:
    const EtatCellule* etat_;     // non possédé (instances partagées)
    const EtatCellule* prochain_;
};

}
