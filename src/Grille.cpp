#include "jdv/Grille.hpp"

#include <stdexcept>

namespace jdv {

Grille::Grille(std::size_t lignes, std::size_t colonnes) : lignes_(lignes), colonnes_(colonnes) {
    if (lignes == 0 || colonnes == 0)
        throw std::invalid_argument("les dimensions de la grille doivent etre strictement positives");
    // On verifie chaque dimension, puis le nombre total de cellules.
    if (lignes > nombreMaxCellules || colonnes > nombreMaxCellules ||
        lignes * colonnes > nombreMaxCellules)
        throw std::invalid_argument("grille trop grande");
    cellules_.resize(lignes * colonnes);
}

std::size_t Grille::index(std::size_t ligne, std::size_t colonne) const {
    if (ligne >= lignes_ || colonne >= colonnes_)
        throw std::out_of_range("position hors de la grille");
    return ligne * colonnes_ + colonne;
}

bool Grille::estVivante(std::size_t ligne, std::size_t colonne) const {
    return cellules_[index(ligne, colonne)].estVivante();
}

void Grille::definir(std::size_t ligne, std::size_t colonne, bool vivante) {
    cellules_[index(ligne, colonne)].definirVivante(vivante);
}

int Grille::voisinsVivants(std::size_t ligne, std::size_t colonne) const {
    index(ligne, colonne); // vérifie la position
    return compterVoisins(ligne, colonne);
}

int Grille::compterVoisins(std::size_t ligne, std::size_t colonne) const {
    const std::size_t ligneMin = ligne == 0 ? 0 : ligne - 1;
    const std::size_t ligneMax = ligne + 1 == lignes_ ? ligne : ligne + 1;
    const std::size_t colMin = colonne == 0 ? 0 : colonne - 1;
    const std::size_t colMax = colonne + 1 == colonnes_ ? colonne : colonne + 1;

    int total = 0;
    for (std::size_t l = ligneMin; l <= ligneMax; ++l)
        for (std::size_t c = colMin; c <= colMax; ++c)
            if ((l != ligne || c != colonne) && cellules_[l * colonnes_ + c].estVivante())
                ++total;
    return total;
}

bool Grille::evoluer(const Regle& regle) {
    for (std::size_t l = 0; l < lignes_; ++l)
        for (std::size_t c = 0; c < colonnes_; ++c)
            cellules_[l * colonnes_ + c].preparer(regle, compterVoisins(l, c));

    bool change = false;
    for (Cellule& cellule : cellules_)
        if (cellule.appliquer()) change = true;
    return change;
}

bool Grille::operator==(const Grille& autre) const {
    if (lignes_ != autre.lignes_ || colonnes_ != autre.colonnes_) return false;
    for (std::size_t i = 0; i < cellules_.size(); ++i)
        if (cellules_[i].estVivante() != autre.cellules_[i].estVivante()) return false;
    return true;
}

}
