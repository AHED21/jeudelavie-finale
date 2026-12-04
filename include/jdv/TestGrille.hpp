#pragma once

#include <cstddef>

#include "jdv/Grille.hpp"
#include "jdv/Regle.hpp"

namespace jdv {

// Vérifie qu'en partant de "initiale", on obtient "attendue" après "iterations" générations.
bool verifierGrille(Grille initiale, const Grille& attendue, std::size_t iterations, const Regle& regle);

}
