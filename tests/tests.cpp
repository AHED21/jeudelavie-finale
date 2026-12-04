// Tests unitaires du jeu de la vie.
// Chaque test affiche "OK" ou "ECHEC". Le programme renvoie 0 si tout passe.
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "jdv/Grille.hpp"
#include "jdv/Jeu.hpp"
#include "jdv/LecteurGrille.hpp"
#include "jdv/Options.hpp"
#include "jdv/Regle.hpp"
#include "jdv/TestGrille.hpp"

namespace {

int echecs = 0;

void verifier(const std::string& nom, bool reussi) {
    std::cout << (reussi ? "OK    : " : "ECHEC : ") << nom << '\n';
    if (!reussi) ++echecs;
}

// Construit une grille a partir d'un texte au meme format que les fichiers.
jdv::Grille grilleDepuisTexte(const std::string& texte) {
    std::istringstream flux(texte);
    const jdv::LecteurGrille lecteur;
    return lecteur.lire(flux);
}

const std::string clignotantVertical =
    "5 5\n"
    "0 0 0 0 0\n"
    "0 0 1 0 0\n"
    "0 0 1 0 0\n"
    "0 0 1 0 0\n"
    "0 0 0 0 0\n";

const std::string clignotantHorizontal =
    "5 5\n"
    "0 0 0 0 0\n"
    "0 0 0 0 0\n"
    "0 1 1 1 0\n"
    "0 0 0 0 0\n"
    "0 0 0 0 0\n";

const std::string bloc =
    "4 4\n"
    "0 0 0 0\n"
    "0 1 1 0\n"
    "0 1 1 0\n"
    "0 0 0 0\n";

const std::string planeur =
    "5 10\n"
    "0 0 1 0 0 0 0 0 0 0\n"
    "0 0 0 1 0 0 0 0 0 0\n"
    "0 1 1 1 0 0 0 0 0 0\n"
    "0 0 0 0 0 0 0 0 0 0\n"
    "0 0 0 0 0 0 0 0 0 0\n";

// Le meme planeur, decale d'une ligne vers le bas et d'une colonne vers la droite.
const std::string planeurDecale =
    "5 10\n"
    "0 0 0 0 0 0 0 0 0 0\n"
    "0 0 0 1 0 0 0 0 0 0\n"
    "0 0 0 0 1 0 0 0 0 0\n"
    "0 0 1 1 1 0 0 0 0 0\n"
    "0 0 0 0 0 0 0 0 0 0\n";

// --- Evolution de l'automate -------------------------------------------------

void testerEvolution(const jdv::Regle& regle) {
    verifier("le clignotant devient horizontal apres 1 iteration",
             jdv::verifierGrille(grilleDepuisTexte(clignotantVertical),
                                 grilleDepuisTexte(clignotantHorizontal), 1, regle));

    verifier("le clignotant revient a sa position apres 2 iterations",
             jdv::verifierGrille(grilleDepuisTexte(clignotantVertical),
                                 grilleDepuisTexte(clignotantVertical), 2, regle));

    verifier("le bloc est stable apres 10 iterations",
             jdv::verifierGrille(grilleDepuisTexte(bloc), grilleDepuisTexte(bloc), 10, regle));

    verifier("le planeur avance en diagonale apres 4 iterations",
             jdv::verifierGrille(grilleDepuisTexte(planeur), grilleDepuisTexte(planeurDecale), 4, regle));

    verifier("une grille vide reste vide",
             jdv::verifierGrille(jdv::Grille(3, 3), jdv::Grille(3, 3), 5, regle));
}

// --- Regle de Conway ---------------------------------------------------------

void testerRegle(const jdv::Regle& regle) {
    verifier("une cellule vivante avec 2 voisines survit", regle.survit(2));
    verifier("une cellule vivante avec 3 voisines survit", regle.survit(3));
    verifier("une cellule vivante avec 1 voisine meurt", !regle.survit(1));
    verifier("une cellule vivante avec 4 voisines meurt", !regle.survit(4));
    verifier("une cellule morte avec 3 voisines nait", regle.nait(3));
    verifier("une cellule morte avec 2 voisines reste morte", !regle.nait(2));
}

// --- Grille ------------------------------------------------------------------

void testerGrille() {
    jdv::Grille grille = grilleDepuisTexte(bloc);
    verifier("la grille a les bonnes dimensions", grille.lignes() == 4 && grille.colonnes() == 4);
    verifier("la cellule (1,1) du bloc est vivante", grille.estVivante(1, 1));
    verifier("la cellule (0,0) du bloc est morte", !grille.estVivante(0, 0));
    verifier("la cellule (1,1) du bloc a 3 voisines vivantes", grille.voisinsVivants(1, 1) == 3);
    verifier("bords fermes : le coin (0,0) a 1 voisine vivante", grille.voisinsVivants(0, 0) == 1);

    bool erreurLevee = false;
    try {
        jdv::Grille vide(0, 5);
    } catch (const std::invalid_argument&) {
        erreurLevee = true;
    }
    verifier("une grille de 0 ligne est refusee", erreurLevee);
}

// --- Lecture d'un fichier ----------------------------------------------------

void testerLecture() {
    bool erreurLevee = false;
    try {
        grilleDepuisTexte("2 2\n0 2\n0 0\n"); // 2 n'est ni vivant ni mort
    } catch (const jdv::ErreurFormat&) {
        erreurLevee = true;
    }
    verifier("une valeur autre que 0 ou 1 est refusee", erreurLevee);

    erreurLevee = false;
    try {
        grilleDepuisTexte("3 3\n0 0 0\n0 0 0\n"); // il manque la 3e ligne
    } catch (const jdv::ErreurFormat&) {
        erreurLevee = true;
    }
    verifier("une ligne manquante est refusee", erreurLevee);
}

// --- Jeu ---------------------------------------------------------------------

void testerJeu() {
    jdv::Jeu jeu(grilleDepuisTexte(clignotantVertical), std::make_unique<jdv::RegleConway>());
    verifier("le jeu demarre a l'iteration 0", jeu.iteration() == 0);
    verifier("le clignotant evolue", jeu.avancer());
    verifier("le compteur passe a 1", jeu.iteration() == 1);

    jdv::Jeu jeuStable(grilleDepuisTexte(bloc), std::make_unique<jdv::RegleConway>());
    verifier("le bloc n'evolue pas", !jeuStable.avancer());
    verifier("le jeu se declare stable", jeuStable.estStable());
}

// --- Ligne de commande -------------------------------------------------------

void testerOptions() {
    const jdv::Options options =
        jdv::Options::analyser({"exemples/planeur.txt", "--iterations", "20", "--graphique"});
    verifier("le fichier d'entree est lu", options.fichierEntree == "exemples/planeur.txt");
    verifier("le nombre d'iterations est lu", options.iterations == 20);
    verifier("le mode graphique est reconnu", options.mode == jdv::Mode::Graphique);

    bool erreurLevee = false;
    try {
        jdv::Options::analyser({"fichier.txt", "--iterations", "abc"});
    } catch (const std::invalid_argument&) {
        erreurLevee = true;
    }
    verifier("un nombre d'iterations invalide est refuse", erreurLevee);

    erreurLevee = false;
    try {
        jdv::Options::analyser({"fichier.txt", "--iterations", "-3"});
    } catch (const std::invalid_argument&) {
        erreurLevee = true;
    }
    verifier("un nombre d'iterations negatif est refuse", erreurLevee);

    erreurLevee = false;
    try {
        jdv::Options::analyser({"--iterations", "10"}); // pas de fichier
    } catch (const std::invalid_argument&) {
        erreurLevee = true;
    }
    verifier("un fichier d'entree manquant est refuse", erreurLevee);
}

}

int main() {
    const jdv::RegleConway regle;

    testerEvolution(regle);
    testerRegle(regle);
    testerGrille();
    testerLecture();
    testerJeu();
    testerOptions();

    std::cout << '\n';
    if (echecs == 0) std::cout << "Tous les tests sont passes.\n";
    else std::cout << echecs << " test(s) en echec.\n";
    return echecs == 0 ? 0 : 1;
}
