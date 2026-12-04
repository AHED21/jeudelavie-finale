#pragma once

#include <cstddef>
#include <memory>

#include "jdv/Grille.hpp"
#include "jdv/Regle.hpp"

namespace jdv {

// Logique métier du jeu de la vie : ne connaît ni la console ni SFML.
class Jeu {
public:
    // La règle est injectée (inversion de dépendance). Elle ne doit pas être nulle.
    Jeu(Grille grille, std::unique_ptr<Regle> regle);

    // Calcule la génération suivante. Retourne false si l'automate n'évolue plus
    // (la grille et le compteur d'itérations restent alors inchangés).
    bool avancer();

    const Grille& grille() const { return grille_; }
    std::size_t iteration() const { return iteration_; }
    bool estStable() const { return stable_; }

private:
    Grille grille_;
    std::unique_ptr<Regle> regle_;
    std::size_t iteration_ = 0;
    bool stable_ = false;
};

}
