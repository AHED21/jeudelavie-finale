#include "jdv/VueGrille.hpp"

namespace jdv {

void VueGrille::actualiser(const Grille& grille, float marge) {
    carres_.clear();
    const float cote = 1.f - marge; // petit espace entre deux cellules

    for (std::size_t l = 0; l < grille.lignes(); ++l) {
        for (std::size_t c = 0; c < grille.colonnes(); ++c) {
            if (!grille.estVivante(l, c)) continue;

            sf::RectangleShape carre(sf::Vector2f(cote, cote));
            carre.setPosition(static_cast<float>(c), static_cast<float>(l));
            carre.setFillColor(sf::Color::White);
            carres_.push_back(carre);
        }
    }
}

void VueGrille::draw(sf::RenderTarget& cible, sf::RenderStates etats) const {
    for (const sf::RectangleShape& carre : carres_) cible.draw(carre, etats);
}

}
