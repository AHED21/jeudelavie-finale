#pragma once

#include <cstddef>
#include <filesystem>
#include <ostream>

#include "jdv/EcrivainGrille.hpp"
#include "jdv/ModeExecution.hpp"

namespace jdv {

// Écrit chaque itération dans un fichier du dossier <fichier_entree>_out.
class ModeConsole final : public ModeExecution {
public:
    ModeConsole(std::filesystem::path dossierSortie, std::size_t iterationsMax, std::ostream& journal);

    void executer(Jeu& jeu) override;

    // "exemples/planeur.txt" -> "exemples/planeur_out"
    static std::filesystem::path dossierPour(const std::filesystem::path& fichierEntree);

private:
    void preparerDossier() const;

    std::filesystem::path dossier_;
    std::size_t iterationsMax_;
    std::ostream& journal_;
    EcrivainGrille ecrivain_;
};

}
