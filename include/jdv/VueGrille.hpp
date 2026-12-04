#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

#include "jdv/Grille.hpp"

namespace jdv {

// Dessine une grille : un carre blanc par cellule vivante.
// Une cellule mesure 1 x 1 unite ; la mise a l'echelle est faite par la vue de la fenetre.
class VueGrille final : public sf::Drawable {
public:
    // Reconstruit les carres ; a appeler quand la grille change.
    void actualiser(const Grille& grille, float marge);

private:
    void draw(sf::RenderTarget& cible, sf::RenderStates etats) const override;

    std::vector<sf::RectangleShape> carres_;
};

}
