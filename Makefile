# Compilation du projet. Une seule commande : make
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
SFML = -lsfml-graphics -lsfml-window -lsfml-system

# Classes du jeu, sans affichage graphique.
COEUR = src/EtatCellule.cpp src/Cellule.cpp src/Grille.cpp src/Jeu.cpp \
        src/LecteurGrille.cpp src/EcrivainGrille.cpp src/ModeConsole.cpp \
        src/TestGrille.cpp src/Options.cpp

# Affichage graphique SFML.
GRAPHIQUE = src/ModeGraphique.cpp src/VueGrille.cpp

.PHONY: all test clean

all: jeu_de_la_vie

jeu_de_la_vie: main.cpp $(COEUR) $(GRAPHIQUE)
	$(CXX) $(CXXFLAGS) main.cpp $(COEUR) $(GRAPHIQUE) -o jeu_de_la_vie $(SFML)

tests_jeu: tests/tests.cpp $(COEUR)
	$(CXX) $(CXXFLAGS) tests/tests.cpp $(COEUR) -o tests_jeu

test: tests_jeu
	./tests_jeu

clean:
	rm -f jeu_de_la_vie tests_jeu
