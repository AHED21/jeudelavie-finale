#pragma once

#include <SFML/Graphics.hpp>
#include <chrono>
#include <cstddef>

#include "jdv/ModeExecution.hpp"

namespace jdv {

// Affichage SFML. Commandes : Haut = plus rapide, Bas = plus lent,
// Espace = pause / reprise, Echap = quitter.
class ModeGraphique final : public ModeExecution {
public:
    ModeGraphique(std::chrono::milliseconds delai, std::size_t iterationsMax);

    void executer(Jeu& jeu) override;

private:
    void traiterEvenements(sf::RenderWindow& fenetre);
    void traiterTouche(sf::Keyboard::Key touche, sf::RenderWindow& fenetre);
    bool estTermine(const Jeu& jeu) const;
    void actualiserTitre(sf::RenderWindow& fenetre, const Jeu& jeu) const;

    std::chrono::milliseconds delai_;
    std::size_t iterationsMax_;
    bool enPause_ = false;
};

}
