#include "jdv/ModeConsole.hpp"

#include <string>
#include <utility>
#include <vector>

namespace jdv {

namespace fs = std::filesystem;

namespace {
const std::string prefixe = "iteration_";
const std::string suffixe = ".txt";

// "iteration_0007.txt" : numero sur 4 chiffres pour que les fichiers se trient bien.
std::string nomFichier(std::size_t iteration) {
    std::string numero = std::to_string(iteration);
    if (numero.size() < 4) numero.insert(0, 4 - numero.size(), '0');
    return prefixe + numero + suffixe;
}

// Vrai pour les fichiers "iteration_....txt" que ce mode a lui-meme generes.
bool estUnResultat(const std::string& nom) {
    const bool bonDebut = nom.find(prefixe) == 0;
    const bool bonneFin = nom.size() > suffixe.size() &&
                          nom.substr(nom.size() - suffixe.size()) == suffixe;
    return bonDebut && bonneFin;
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
