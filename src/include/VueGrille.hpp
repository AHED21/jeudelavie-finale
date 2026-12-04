#pragma once

#include <SFML/Graphics.hpp>

#include "jdv/Grille.hpp"

namespace jdv {

// Dessine une grille. Une cellule mesure 1 x 1 unité : la mise à l'échelle
// est assurée par la vue de la fenêtre.
class VueGrille final : public sf::Drawable {
public:
    // Reconstruit la géométrie ; à appeler quand la grille change.
    void actualiser(const Grille& grille, float marge);

private:
    void draw(sf::RenderTarget& cible, sf::RenderStates etats) const override;

    sf::VertexArray sommets_{sf::Quads};
};

}
