#include "jdv/TestGrille.hpp"

namespace jdv {

bool verifierGrille(Grille initiale, const Grille& attendue, std::size_t iterations, const Regle& regle) {
    for (std::size_t i = 0; i < iterations; ++i)
        if (!initiale.evoluer(regle)) break; // stable : les générations suivantes sont identiques
    return initiale == attendue;
}

}
