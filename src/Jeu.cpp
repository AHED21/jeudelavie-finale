#include "jdv/Jeu.hpp"

#include <stdexcept>
#include <utility>

namespace jdv {

Jeu::Jeu(Grille grille, std::unique_ptr<Regle> regle)
    : grille_(std::move(grille)), regle_(std::move(regle)) {
    if (!regle_) throw std::invalid_argument("la regle est obligatoire");
}

bool Jeu::avancer() {
    if (stable_) return false;
    if (!grille_.evoluer(*regle_)) {
        stable_ = true;
        return false;
    }
    ++iteration_;
    return true;
}

}
