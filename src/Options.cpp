#include "jdv/Options.hpp"

#include <sstream>
#include <stdexcept>

namespace jdv {

namespace {
// Convertit un texte en nombre entier, avec un message clair si ce n'est pas un nombre.
std::size_t lireEntier(const std::string& texte, const std::string& option) {
    std::istringstream flux(texte);
    long long valeur = 0;

    // 1) le texte doit commencer par un nombre
    if (!(flux >> valeur)) throw std::invalid_argument(option + " attend un nombre entier");

    // 2) il ne doit rien y avoir apres le nombre (refuse "12abc")
    std::string reste;
    if (flux >> reste) throw std::invalid_argument(option + " attend un nombre entier");

    // 3) le nombre doit rester dans les limites acceptees
    if (valeur < 0 || valeur > 1000000)
        throw std::invalid_argument(option + " attend un entier entre 0 et 1000000");

    return static_cast<std::size_t>(valeur);
}

// Vrai si l'argument commence par "--" : c'est une option, pas un nom de fichier.
bool estUneOption(const std::string& argument) {
    return argument.size() >= 2 && argument[0] == '-' && argument[1] == '-';
}
}

Options Options::analyser(const std::vector<std::string>& arguments) {
    Options options;

    for (std::size_t i = 0; i < arguments.size(); ++i) {
        const std::string& argument = arguments[i];

        // Les options ci-dessous attendent une valeur juste apres elles.
        if (argument == "--verifier" || argument == "--iterations" || argument == "--delai") {
            if (i + 1 >= arguments.size())
                throw std::invalid_argument("valeur manquante apres " + argument);

            const std::string& valeur = arguments[i + 1];
            ++i; // on saute la valeur au tour suivant

            if (argument == "--verifier") {
                options.mode = Mode::Verification;
                options.fichierAttendu = valeur;
            } else if (argument == "--iterations") {
                options.iterations = lireEntier(valeur, argument);
            } else {
                options.delai = std::chrono::milliseconds(lireEntier(valeur, argument));
            }
        } else if (argument == "--aide") {
            options.mode = Mode::Aide;
            return options;
        } else if (argument == "--console") {
            options.mode = Mode::Console;
        } else if (argument == "--graphique") {
            options.mode = Mode::Graphique;
        } else if (estUneOption(argument)) {
            throw std::invalid_argument("option inconnue : " + argument);
        } else if (options.fichierEntree.empty()) {
            options.fichierEntree = argument;
        } else {
            throw std::invalid_argument("argument en trop : " + argument);
        }
    }

    if (options.fichierEntree.empty()) throw std::invalid_argument("fichier d'entree manquant");
    return options;
}

std::string Options::aide() {
    return "Usage : jeu_de_la_vie <fichier> [options]\n"
           "  --console             ecrit chaque iteration dans <fichier>_out (par defaut)\n"
           "  --graphique           affiche la simulation avec SFML\n"
           "  --iterations N        nombre maximal d'iterations (defaut : 100)\n"
           "  --delai MS            duree entre deux iterations en mode graphique (defaut : 200)\n"
           "  --verifier ATTENDU    compare la grille apres N iterations au fichier ATTENDU\n"
           "  --aide                affiche cette aide\n"
           "Mode graphique : Haut/Bas = vitesse, Espace = pause, Echap = quitter.\n";
}

}
