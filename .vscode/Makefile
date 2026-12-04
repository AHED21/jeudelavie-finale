# =============================================================================
#  Makefile du projet « Jeu de la vie » (projet de POO en C++ - CESI)
#
#  Cibles principales :
#      make            compile l'application et les tests
#      make app        compile uniquement l'application (nécessite SFML)
#      make test       compile puis exécute les tests unitaires
#      make demo       lance le mode console sur l'exemple du planeur
#      make clean      supprime tout ce qui a été généré
#      make aide       rappelle ces commandes
#
#  Sous Windows, le chemin de SFML est déduit du dossier de l'utilisateur. Il
#  peut être imposé à la main :  make SFML_DIR=C:/chemin/vers/SFML-2.6.2
# =============================================================================

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2
CPPFLAGS += -Iinclude -MMD -MP

BUILD_DIR = build

# ---- Détection de SFML et des particularités de Windows ---------------------
ifeq ($(OS),Windows_NT)
    SFML_DIR    ?= $(subst \,/,$(USERPROFILE))/SFML-2.6.2
    SUFFIXE_EXE  = .exe
else
    SFML_DIR    ?=
    SUFFIXE_EXE  =
endif

ifneq ($(strip $(SFML_DIR)),)
    # -isystem (et non -I) : les avertissements des en-têtes de SFML, qui ne
    # font pas partie de notre code, ne sont pas remontés.
    CPPFLAGS    += -isystem $(SFML_DIR)/include
    SFML_LDFLAGS = -L$(SFML_DIR)/lib
endif
SFML_LIBS = -lsfml-graphics -lsfml-window -lsfml-system

# Sous Windows, les bibliothèques dynamiques de SFML doivent se trouver à côté
# de l'exécutable pour qu'il puisse démarrer.
ifeq ($(OS),Windows_NT)
    DLLS_SFML = $(BUILD_DIR)/sfml-graphics-2.dll \
                $(BUILD_DIR)/sfml-window-2.dll \
                $(BUILD_DIR)/sfml-system-2.dll
else
    DLLS_SFML =
endif

# ---- Sources ----------------------------------------------------------------
# Le cœur du projet (métier + fichiers + console) ne dépend PAS de SFML :
# c'est lui qui est utilisé par les tests unitaires.
SOURCES_COEUR = \
    src/EtatVivant.cpp \
    src/EtatMort.cpp \
    src/Cellule.cpp \
    src/Grille.cpp \
    src/RegleConway.cpp \
    src/Jeu.cpp \
    src/LecteurFichier.cpp \
    src/EcrivainFichier.cpp \
    src/AffichageConsole.cpp \
    src/AnalyseurArguments.cpp \
    src/VerificationGrille.cpp \
    src/ConfigurationConsole.cpp

# Seules ces deux sources incluent SFML.
SOURCES_GRAPHIQUE = \
    src/AffichageGraphique.cpp

SOURCE_PRINCIPALE = src/main.cpp
SOURCES_TESTS     = tests/tests_unitaires.cpp

OBJETS_COEUR      = $(SOURCES_COEUR:%.cpp=$(BUILD_DIR)/%.o)
OBJETS_GRAPHIQUE  = $(SOURCES_GRAPHIQUE:%.cpp=$(BUILD_DIR)/%.o)
OBJET_PRINCIPAL   = $(SOURCE_PRINCIPALE:%.cpp=$(BUILD_DIR)/%.o)
OBJETS_TESTS      = $(SOURCES_TESTS:%.cpp=$(BUILD_DIR)/%.o)
TOUS_LES_OBJETS   = $(OBJETS_COEUR) $(OBJETS_GRAPHIQUE) $(OBJET_PRINCIPAL) $(OBJETS_TESTS)

EXE_APP   = $(BUILD_DIR)/jeu_de_la_vie$(SUFFIXE_EXE)
EXE_TESTS = $(BUILD_DIR)/tests_jeu_de_la_vie$(SUFFIXE_EXE)

# =============================================================================
#  Règles
# =============================================================================
.PHONY: all app tests test demo clean aide

all: app tests

app: $(EXE_APP)

tests: $(EXE_TESTS)

# L'application : métier + affichages + programme principal, liée à SFML.
$(EXE_APP): $(OBJETS_COEUR) $(OBJETS_GRAPHIQUE) $(OBJET_PRINCIPAL) $(DLLS_SFML)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(OBJETS_COEUR) $(OBJETS_GRAPHIQUE) $(OBJET_PRINCIPAL) \
	    -o $@ $(SFML_LDFLAGS) $(SFML_LIBS)
	@echo "Application compilee : $@"

# Les tests ne sont PAS liés à SFML : ils vérifient uniquement le métier.
$(EXE_TESTS): $(OBJETS_COEUR) $(OBJETS_TESTS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(OBJETS_COEUR) $(OBJETS_TESTS) -o $@
	@echo "Tests compiles : $@"

# Compilation d'un fichier source quelconque.
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

# Copie des bibliothèques dynamiques de SFML (Windows uniquement).
$(BUILD_DIR)/%.dll: $(SFML_DIR)/bin/%.dll
	@mkdir -p $(dir $@)
	cp "$<" "$@"

test: $(EXE_TESTS)
	@echo "=== Execution des tests unitaires ==="
	@$(EXE_TESTS)

demo: $(EXE_APP)
	@echo "=== Mode console sur exemples/planeur.txt ==="
	@$(EXE_APP) console exemples/planeur.txt 12

clean:
	rm -rf $(BUILD_DIR)
	@echo "Dossier $(BUILD_DIR) supprime."

aide:
	@echo "Cibles disponibles :"
	@echo "  make          compile l'application et les tests"
	@echo "  make app      compile l'application (mode console + mode graphique)"
	@echo "  make test     compile puis execute les tests unitaires"
	@echo "  make demo     lance le mode console sur exemples/planeur.txt"
	@echo "  make clean    supprime le dossier build"

# Prise en compte automatique des dépendances aux fichiers d'en-tête :
# modifier un .h recompile les .cpp concernés.
-include $(TOUS_LES_OBJETS:.o=.d)
