#include "jdv/Options.hpp"

#include <charconv>
#include <stdexcept>

namespace jdv {

namespace {
std::size_t lireEntier(const std::string& texte, const std::string& option) {
    std::size_t valeur = 0;
    const char* fin = texte.data() + texte.size();
    const auto resultat = std::from_chars(texte.data(), fin, valeur);
    if (texte.empty() || resultat.ec != std::errc() || resultat.ptr != fin || valeur > 1'000'000)
        throw std::invalid_argument(option + " attend un entier entre 0 et 1000000");
    return valeur;
}
}

Options Options::analyser(const std::vector<std::string>& arguments) {
    Options options;
    for (std::size_t i = 0; i < arguments.size(); ++i) {
        const std::string& argument = arguments[i];
        const auto valeur = [&]() -> const std::string& {
            if (i + 1 >= arguments.size()) throw std::invalid_argument("valeur manquante apres " + argument);
            return arguments[++i];
        };

        if (argument == "--aide") {
            options.mode = Mode::Aide;
            return options;
        } else if (argument == "--console") {
            options.mode = Mode::Console;
        } else if (argument == "--graphique") {
            options.mode = Mode::Graphique;
        } else if (argument == "--verifier") {
            options.mode = Mode::Verification;
            options.fichierAttendu = valeur();
        } else if (argument == "--iterations") {
            options.iterations = lireEntier(valeur(), argument);
        } else if (argument == "--delai") {
            options.delai = std::chrono::milliseconds(lireEntier(valeur(), argument));
        } else if (argument.rfind("--", 0) == 0) {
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
