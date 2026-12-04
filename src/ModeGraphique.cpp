#include "ModeGraphique.hpp"

#include <optional>
#include <stdexcept>
#include <string>

#include "VueGrille.hpp"

namespace {
const int delaiMin = 10;              // millisecondes entre deux generations
const int delaiMax = 5000;
const float pixelsParCellule = 20.f;  // taille d'une cellule a l'ecran
const float largeurMax = 1200.f;      // la fenetre ne depasse pas cette taille
const float hauteurMax = 800.f;
const float marge = 0.05f;            // espace entre deux cellules
}

ModeGraphique::ModeGraphique(std::chrono::milliseconds delai, std::size_t iterationsMax)
    : delai_(delai), iterationsMax_(iterationsMax) {
    if (delai_.count() < delaiMin) delai_ = std::chrono::milliseconds(delaiMin);
    if (delai_.count() > delaiMax) delai_ = std::chrono::milliseconds(delaiMax);
}

void ModeGraphique::executer(Jeu& jeu) {
    const float colonnes = static_cast<float>(jeu.grille().colonnes());
    const float lignes = static_cast<float>(jeu.grille().lignes());

    // Une cellule occupe 20 pixels, sauf si la fenetre devient trop grande.
    float echelle = pixelsParCellule;
    if (colonnes * echelle > largeurMax) echelle = largeurMax / colonnes;
    if (lignes * echelle > hauteurMax) echelle = hauteurMax / lignes;

    const unsigned largeur = static_cast<unsigned>(colonnes * echelle);
    const unsigned hauteur = static_cast<unsigned>(lignes * echelle);

    sf::RenderWindow fenetre(sf::VideoMode({largeur, hauteur}), "Jeu de la vie");
    if (!fenetre.isOpen()) throw std::runtime_error("impossible d'ouvrir la fenetre graphique");
    fenetre.setFramerateLimit(60);
    // La vue fait correspondre une cellule a une unite : la grille remplit la fenetre.
    fenetre.setView(sf::View(sf::FloatRect({0.f, 0.f}, {colonnes, lignes})));

    VueGrille vue;
    vue.actualiser(jeu.grille(), marge);
    sf::Clock horloge;

    while (fenetre.isOpen()) {
        traiterEvenements(fenetre);
        if (!fenetre.isOpen()) break;

        // On avance d'une generation seulement quand le delai est ecoule.
        const bool delaiEcoule = horloge.getElapsedTime().asMilliseconds() >= delai_.count();
        if (!enPause_ && !estTermine(jeu) && delaiEcoule) {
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
    // Depuis SFML 3, pollEvent renvoie un evenement optionnel : vide s'il n'y en a plus.
    while (const std::optional<sf::Event> evenement = fenetre.pollEvent()) {
        if (evenement->is<sf::Event::Closed>()) {
            fenetre.close();
        } else if (const sf::Event::KeyPressed* touche = evenement->getIf<sf::Event::KeyPressed>()) {
            traiterTouche(touche->code, fenetre);
        }
    }
}

void ModeGraphique::traiterTouche(sf::Keyboard::Key touche, sf::RenderWindow& fenetre) {
    if (touche == sf::Keyboard::Key::Up) {
        delai_ /= 2;
        if (delai_.count() < delaiMin) delai_ = std::chrono::milliseconds(delaiMin);
    } else if (touche == sf::Keyboard::Key::Down) {
        delai_ *= 2;
        if (delai_.count() > delaiMax) delai_ = std::chrono::milliseconds(delaiMax);
    } else if (touche == sf::Keyboard::Key::Space) {
        enPause_ = !enPause_;
    } else if (touche == sf::Keyboard::Key::Escape) {
        fenetre.close();
    }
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
