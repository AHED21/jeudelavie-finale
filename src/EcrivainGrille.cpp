#include "jdv/EcrivainGrille.hpp"

#include <fstream>
#include <stdexcept>

namespace jdv {

void EcrivainGrille::ecrire(std::ostream& flux, const Grille& grille) const {
    flux << grille.lignes() << ' ' << grille.colonnes() << '\n';
    for (std::size_t l = 0; l < grille.lignes(); ++l) {
        for (std::size_t c = 0; c < grille.colonnes(); ++c) {
            if (c > 0) flux << ' ';
            flux << (grille.estVivante(l, c) ? '1' : '0');
        }
        flux << '\n';
    }
}

void EcrivainGrille::ecrireFichier(const std::filesystem::path& chemin, const Grille& grille) const {
    std::ofstream flux(chemin);
    if (!flux) throw std::runtime_error("impossible de creer : " + chemin.string());
    ecrire(flux, grille);
    flux.flush();
    if (!flux) throw std::runtime_error("erreur d'ecriture : " + chemin.string());
}

}
