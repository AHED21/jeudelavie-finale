#include "jdv/VueGrille.hpp"

namespace jdv {

void VueGrille::actualiser(const Grille& grille, float marge) {
    sommets_.clear();
    const float cote = 1.f - marge;
    for (std::size_t l = 0; l < grille.lignes(); ++l) {
        for (std::size_t c = 0; c < grille.colonnes(); ++c) {
            if (!grille.estVivante(l, c)) continue;
            const float x = static_cast<float>(c);
            const float y = static_cast<float>(l);
            sommets_.append(sf::Vertex(sf::Vector2f(x, y), sf::Color::White));
            sommets_.append(sf::Vertex(sf::Vector2f(x + cote, y), sf::Color::White));
            sommets_.append(sf::Vertex(sf::Vector2f(x + cote, y + cote), sf::Color::White));
            sommets_.append(sf::Vertex(sf::Vector2f(x, y + cote), sf::Color::White));
        }
    }
}

// Un seul appel de dessin pour toutes les cellules vivantes.
void VueGrille::draw(sf::RenderTarget& cible, sf::RenderStates etats) const {
    cible.draw(sommets_, etats);
}

}
