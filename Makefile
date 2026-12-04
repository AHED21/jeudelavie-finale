CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS += -Iinclude

COEUR = src/EtatCellule.cpp src/Cellule.cpp src/Grille.cpp src/Jeu.cpp \
        src/LecteurGrille.cpp src/EcrivainGrille.cpp src/ModeConsole.cpp \
        src/TestGrille.cpp src/Options.cpp
GUI = src/ModeGraphique.cpp src/VueGrille.cpp
ENTETES = $(wildcard include/jdv/*.hpp)

.PHONY: all console test clean

all: jeu_de_la_vie

# Version complete (necessite : sudo apt-get install libsfml-dev)
jeu_de_la_vie: main.cpp $(COEUR) $(GUI) $(ENTETES)
	$(CXX) $(CPPFLAGS) -DJDV_AVEC_SFML $(CXXFLAGS) main.cpp $(COEUR) $(GUI) -o $@ -lsfml-graphics -lsfml-window -lsfml-system

# Version sans SFML
console: main.cpp $(COEUR) $(ENTETES)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) main.cpp $(COEUR) -o jeu_de_la_vie_console

tests_jdv: tests/tests.cpp $(COEUR) $(ENTETES)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/tests.cpp $(COEUR) -o $@

test: tests_jdv
	./tests_jdv

clean:
	rm -f jeu_de_la_vie jeu_de_la_vie_console tests_jdv *.exe
