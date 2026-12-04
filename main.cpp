#include <exception>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "jdv/Jeu.hpp"
#include "jdv/LecteurGrille.hpp"
#include "jdv/ModeConsole.hpp"
#include "jdv/Options.hpp"
#include "jdv/TestGrille.hpp"
#ifdef JDV_AVEC_SFML
#include "jdv/ModeGraphique.hpp"
#endif

namespace {
// Seul endroit qui construit les modes d'exécution concrets.
std::unique_ptr<jdv::ModeExecution> creerMode(const jdv::Options& options) {
    if (options.mode == jdv::Mode::Graphique) {
#ifdef JDV_AVEC_SFML
        return std::make_unique<jdv::ModeGraphique>(options.delai, options.iterations);
#else
        throw std::runtime_error("programme compile sans SFML : mode graphique indisponible");
#endif
    }
    return std::make_unique<jdv::ModeConsole>(jdv::ModeConsole::dossierPour(options.fichierEntree),
                                              options.iterations, std::cout);
}
}

int main(int argc, char* argv[]) {
    try {
        const jdv::Options options = jdv::Options::analyser(std::vector<std::string>(argv + 1, argv + argc));
        if (options.mode == jdv::Mode::Aide) {
            std::cout << jdv::Options::aide();
            return 0;
        }

        const jdv::LecteurGrille lecteur;
        jdv::Grille grille = lecteur.lireFichier(options.fichierEntree);

        if (options.mode == jdv::Mode::Verification) {
            const jdv::Grille attendue = lecteur.lireFichier(options.fichierAttendu);
            const bool correct =
                jdv::verifierGrille(std::move(grille), attendue, options.iterations, jdv::RegleConway{});
            std::cout << (correct ? "OK : grille conforme\n" : "ECHEC : grille differente\n");
            return correct ? 0 : 1;
        }

        jdv::Jeu jeu(std::move(grille), std::make_unique<jdv::RegleConway>());
        creerMode(options)->executer(jeu);
        return 0;
    } catch (const std::invalid_argument& erreur) {
        std::cerr << "Erreur : " << erreur.what() << "\n\n" << jdv::Options::aide();
        return 2;
    } catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << '\n';
        return 2;
    }
}
