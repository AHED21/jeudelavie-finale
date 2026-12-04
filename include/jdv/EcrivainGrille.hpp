#pragma once

#include <filesystem>
#include <ostream>

#include "jdv/Grille.hpp"

namespace jdv {

// Écrit une grille dans le même format que le fichier d'entrée.
class EcrivainGrille {
public:
    void ecrire(std::ostream& flux, const Grille& grille) const;
    void ecrireFichier(const std::filesystem::path& chemin, const Grille& grille) const;
};

}
