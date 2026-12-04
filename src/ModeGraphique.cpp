#include "jdv/ModeGraphique.hpp"

#include <algorithm>
#include <stdexcept>
#include <string>

#include "jdv/VueGrille.hpp"

namespace jdv {

namespace {
using std::chrono::milliseconds;
constexpr milliseconds delaiMin{10};
constexpr milliseconds delaiMax{5000};
constexpr float largeurMax = 1200.f;
constexpr float hauteurMax = 800.f;
constexpr float largeurSouhaitee = 640.f; // assez large pour lire le titre
constexpr float pixelsParCellule = 20.f;
}

ModeGraphique::ModeGraphique(milliseconds delai, std::size_t iterationsMax)
    : delai_(std::clamp(delai, delaiMin, delaiMax)), iterationsMax_(iterationsMax) {}

void ModeGraphique::executer(Jeu& jeu) {
    const float colonnes = static_cast<float>(jeu.grille().colonnes());
    const float lignes = static_cast<float>(jeu.grille().lignes());
    // Les petites grilles sont agrandies, les grandes sont réduites pour tenir à l'écran.
    const float ideale = std::max(pixelsParCellule, largeurSouhaitee / colonnes);
    const float echelle = std::min({ideale, largeurMax / colonnes, hauteurMax / lignes});
    const unsigned largeur = static_cast<unsigned>(std::max(1.f, colonnes * echelle));
    const unsigned hauteur = static_cast<unsigned>(std::max(1.f, lignes * echelle));
    // Séparation d'un pixel entre cellules, seulement si elles sont assez grandes.
    const float marge = echelle >= 4.f ? 1.f / echelle : 0.f;

    sf::RenderWindow fenetre(sf::VideoMode(largeur, hauteur), "Jeu de la vie");
    if (!fenetre.isOpen()) throw std::runtime_error("impossible d'ouvrir la fenetre graphique");
    fenetre.setFramerateLimit(60);
    fenetre.setView(sf::View(sf::FloatRect(0.f, 0.f, colonnes, lignes)));

    VueGrille vue;
    vue.actualiser(jeu.grille(), marge);
    sf::Clock horloge;

    // La boucle reste réactive : on n'endort jamais le programme pendant tout le délai.
    while (fenetre.isOpen()) {
        traiterEvenements(fenetre);
        if (!fenetre.isOpen()) break;

        if (!enPause_ && !estTermine(jeu) && horloge.getElapsedTime().asMilliseconds() >= delai_.count()) {
            if (jeu.avancer()) vue.actualiser(jeu.grille(), marge);
            horloge.restart();
        }

        actualiserTitre(fenetre, jeu);
        fenetre.clear(sf::Color(25, 25, 25));
        fenetre.draw(vue);
        fenetre.display();
    }
}

void ModeGraphique::traiterEvenements(sf::RenderWindow& fenetre) {
    sf::Event evenement;
    while (fenetre.pollEvent(evenement)) {
        if (evenement.type == sf::Event::Closed) fenetre.close();
        else if (evenement.type == sf::Event::KeyPressed) traiterTouche(evenement.key.code, fenetre);
    }
}

void ModeGraphique::traiterTouche(sf::Keyboard::Key touche, sf::RenderWindow& fenetre) {
    if (touche == sf::Keyboard::Up) delai_ = std::max(delaiMin, delai_ / 2);
    else if (touche == sf::Keyboard::Down) delai_ = std::min(delaiMax, delai_ * 2);
    else if (touche == sf::Keyboard::Space) enPause_ = !enPause_;
    else if (touche == sf::Keyboard::Escape) fenetre.close();
}

bool ModeGraphique::estTermine(const Jeu& jeu) const {
    return jeu.estStable() || jeu.iteration() >= iterationsMax_;
}

void ModeGraphique::actualiserTitre(sf::RenderWindow& fenetre, const Jeu& jeu) const {
    std::string titre = "Jeu de la vie - iteration " + std::to_string(jeu.iteration()) +
                        " - delai " + std::to_string(delai_.count()) + " ms";
    if (jeu.estStable()) titre += " - stable";
    else if (estTermine(jeu)) titre += " - termine";
    else if (enPause_) titre += " - pause";
    fenetre.setTitle(titre);
}

}
