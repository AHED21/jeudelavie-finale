#include "jdv/ModeConsole.hpp"

#include <string>
#include <utility>
#include <vector>

namespace jdv {

namespace fs = std::filesystem;

namespace {
const std::string prefixe = "iteration_";
const std::string suffixe = ".txt";

std::string nomFichier(std::size_t iteration) {
    std::string numero = std::to_string(iteration);
    if (numero.size() < 4) numero.insert(0, 4 - numero.size(), '0');
    return prefixe + numero + suffixe;
}

// Vrai uniquement pour les fichiers que ce mode génère lui-même.
bool estUnResultat(const std::string& nom) {
    if (nom.size() <= prefixe.size() + suffixe.size()) return false;
    if (nom.compare(0, prefixe.size(), prefixe) != 0) return false;
    if (nom.compare(nom.size() - suffixe.size(), suffixe.size(), suffixe) != 0) return false;
    const std::string numero = nom.substr(prefixe.size(), nom.size() - prefixe.size() - suffixe.size());
    return numero.find_first_not_of("0123456789") == std::string::npos;
}
}

ModeConsole::ModeConsole(fs::path dossierSortie, std::size_t iterationsMax, std::ostream& journal)
    : dossier_(std::move(dossierSortie)), iterationsMax_(iterationsMax), journal_(journal) {}

fs::path ModeConsole::dossierPour(const fs::path& fichierEntree) {
    fs::path dossier = fichierEntree.parent_path() / fichierEntree.stem();
    dossier += "_out";
    return dossier;
}

void ModeConsole::preparerDossier() const {
    fs::create_directories(dossier_);
    // Supprime les résultats d'une exécution précédente pour ne pas fausser la correction.
    std::vector<fs::path> anciens;
    for (const auto& entree : fs::directory_iterator(dossier_))
        if (entree.is_regular_file() && estUnResultat(entree.path().filename().string()))
            anciens.push_back(entree.path());
    for (const auto& chemin : anciens) fs::remove(chemin);
}

void ModeConsole::executer(Jeu& jeu) {
    preparerDossier();
    while (jeu.iteration() < iterationsMax_ && jeu.avancer())
        ecrivain_.ecrireFichier(dossier_ / nomFichier(jeu.iteration()), jeu.grille());

    if (jeu.estStable())
        journal_ << "Automate stable apres " << jeu.iteration() << " iteration(s).\n";
    else
        journal_ << "Nombre maximal d'iterations atteint (" << jeu.iteration() << ").\n";
    journal_ << "Resultats dans : " << dossier_.string() << '\n';
}

}
