#include <exception>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "Jeu.hpp"
#include "LecteurGrille.hpp"
#include "ModeConsole.hpp"
#include "ModeGraphique.hpp"
#include "Options.hpp"
#include "TestGrille.hpp"

namespace {
// Seul endroit qui construit les modes d'execution concrets.
std::unique_ptr<ModeExecution> creerMode(const Options& options) {
    if (options.mode == Mode::Graphique)
        return std::make_unique<ModeGraphique>(options.delai, options.iterations);

    return std::make_unique<ModeConsole>(ModeConsole::dossierPour(options.fichierEntree),
                                              options.iterations, std::cout);
}
}

int main(int argc, char* argv[]) {
    try {
        const Options options = Options::analyser(std::vector<std::string>(argv + 1, argv + argc));
        if (options.mode == Mode::Aide) {
            std::cout << Options::aide();
            return 0;
        }

        const LecteurGrille lecteur;
        Grille grille = lecteur.lireFichier(options.fichierEntree);

        if (options.mode == Mode::Verification) {
            const Grille attendue = lecteur.lireFichier(options.fichierAttendu);
            const bool correct =
                verifierGrille(std::move(grille), attendue, options.iterations, RegleConway{});
            std::cout << (correct ? "OK : grille conforme\n" : "ECHEC : grille differente\n");
            return correct ? 0 : 1;
        }

        Jeu jeu(std::move(grille), std::make_unique<RegleConway>());
        creerMode(options)->executer(jeu);
        return 0;
    } catch (const std::invalid_argument& erreur) {
        std::cerr << "Erreur : " << erreur.what() << "\n\n" << Options::aide();
        return 2;
    } catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << '\n';
        return 2;
    }
}
