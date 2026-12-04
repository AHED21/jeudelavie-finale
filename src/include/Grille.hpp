#pragma once

#include <cstddef>
#include <vector>

#include "jdv/Cellule.hpp"

namespace jdv {

// Grille rectangulaire à bords fermés : hors de la grille, il n'y a pas de voisin.
// Les cellules sont stockées ligne par ligne dans un tableau contigu.
class Grille {
public:
    static constexpr std::size_t nombreMaxCellules = 25'000'000;

    // Lève std::invalid_argument si une dimension est nulle ou la grille trop grande.
    Grille(std::size_t lignes, std::size_t colonnes);

    std::size_t lignes() const { return lignes_; }
    std::size_t colonnes() const { return colonnes_; }

    // Lèvent std::out_of_range hors de la grille.
    bool estVivante(std::size_t ligne, std::size_t colonne) const;
    void definir(std::size_t ligne, std::size_t colonne, bool vivante);
    int voisinsVivants(std::size_t ligne, std::size_t colonne) const;

    // Passe à la génération suivante ; retourne true si au moins une cellule a changé.
    bool evoluer(const Regle& regle);

    bool operator==(const Grille& autre) const;
    bool operator!=(const Grille& autre) const { return !(*this == autre); }

private:
    std::size_t index(std::size_t ligne, std::size_t colonne) const;
    int compterVoisins(std::size_t ligne, std::size_t colonne) const;

    std::size_t lignes_;
    std::size_t colonnes_;
    std::vector<Cellule> cellules_;
};

}
