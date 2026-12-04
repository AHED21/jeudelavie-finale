#include "jdv/LecteurGrille.hpp"

#include <charconv>
#include <fstream>
#include <sstream>
#include <string>

namespace jdv {

namespace {
// Lit la prochaine ligne non vide et la découpe en mots.
bool ligneSuivante(std::istream& flux, std::istringstream& mots) {
    std::string ligne;
    while (std::getline(flux, ligne)) {
        if (ligne.find_first_not_of(" \t\r") != std::string::npos) {
            mots.clear();
            mots.str(ligne);
            return true;
        }
    }
    return false;
}

std::size_t lireDimension(std::istringstream& mots) {
    std::string mot;
    std::size_t valeur = 0;
    if (mots >> mot) {
        const char* fin = mot.data() + mot.size();
        const auto resultat = std::from_chars(mot.data(), fin, valeur);
        if (resultat.ec == std::errc() && resultat.ptr == fin && valeur > 0) return valeur;
    }
    throw ErreurFormat("premiere ligne invalide : attendu \"lignes colonnes\" (entiers positifs)");
}

Grille creerGrille(std::size_t lignes, std::size_t colonnes) {
    try {
        return Grille(lignes, colonnes);
    } catch (const std::invalid_argument& erreur) {
        throw ErreurFormat(erreur.what());
    }
}
}

Grille LecteurGrille::lire(std::istream& flux) const {
    std::istringstream mots;
    std::string mot;
    if (!ligneSuivante(flux, mots)) throw ErreurFormat("fichier vide");

    const std::size_t lignes = lireDimension(mots);
    const std::size_t colonnes = lireDimension(mots);
    if (mots >> mot) throw ErreurFormat("premiere ligne invalide : valeurs en trop");

    Grille grille = creerGrille(lignes, colonnes);
    for (std::size_t l = 0; l < lignes; ++l) {
        const std::string numero = std::to_string(l + 1);
        if (!ligneSuivante(flux, mots)) throw ErreurFormat("ligne " + numero + " de la grille manquante");
        for (std::size_t c = 0; c < colonnes; ++c) {
            if (!(mots >> mot)) throw ErreurFormat("ligne " + numero + " de la grille : trop peu de valeurs");
            if (mot != "0" && mot != "1")
                throw ErreurFormat("ligne " + numero + " de la grille : valeur \"" + mot + "\" (attendu 0 ou 1)");
            grille.definir(l, c, mot == "1");
        }
        if (mots >> mot) throw ErreurFormat("ligne " + numero + " de la grille : trop de valeurs");
    }
    if (ligneSuivante(flux, mots)) throw ErreurFormat("contenu en trop apres la grille");
    return grille;
}

Grille LecteurGrille::lireFichier(const std::filesystem::path& chemin) const {
    if (!std::filesystem::is_regular_file(chemin))
        throw std::runtime_error("fichier introuvable : " + chemin.string());
    std::ifstream flux(chemin);
    if (!flux) throw std::runtime_error("impossible d'ouvrir : " + chemin.string());
    return lire(flux);
}

}
