#include "jdv/Cellule.hpp"

namespace jdv {

namespace {
const EtatCellule& etatPour(bool vivante) {
    if (vivante) return EtatVivant::instance();
    return EtatMort::instance();
}
}

Cellule::Cellule(bool vivante) : etat_(&etatPour(vivante)), prochain_(etat_) {}

void Cellule::definirVivante(bool vivante) {
    etat_ = &etatPour(vivante);
    prochain_ = etat_;
}

void Cellule::preparer(const Regle& regle, int voisinsVivants) {
    prochain_ = &etat_->suivant(regle, voisinsVivants);
}

bool Cellule::appliquer() {
    const bool change = prochain_ != etat_;
    etat_ = prochain_;
    return change;
}

}
