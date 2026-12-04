#pragma once

#include <cstddef>

#include "Grille.hpp"
#include "Regle.hpp"

// Vérifie qu'en partant de "initiale", on obtient "attendue" après "iterations" générations.
bool verifierGrille(Grille initiale, const Grille& attendue, std::size_t iterations, const Regle& regle);
