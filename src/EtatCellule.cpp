#include "jdv/EtatCellule.hpp"
#include "jdv/Regle.hpp"

namespace jdv {

const EtatVivant& EtatVivant::instance() {
    static const EtatVivant etat;
    return etat;
}

const EtatMort& EtatMort::instance() {
    static const EtatMort etat;
    return etat;
}

const EtatCellule& EtatVivant::suivant(const Regle& regle, int voisinsVivants) const {
    if (regle.survit(voisinsVivants)) return *this;
    return EtatMort::instance();
}

const EtatCellule& EtatMort::suivant(const Regle& regle, int voisinsVivants) const {
    if (regle.nait(voisinsVivants)) return EtatVivant::instance();
    return *this;
}

}
