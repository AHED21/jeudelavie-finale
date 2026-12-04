cmake_minimum_required(VERSION 3.16)
project(jeu_de_la_vie LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT MSVC)
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Logique métier : aucune dépendance à SFML.
add_library(jdv_coeur
  src/EtatCellule.cpp src/Cellule.cpp src/Grille.cpp src/Jeu.cpp
  src/LecteurGrille.cpp src/EcrivainGrille.cpp src/ModeConsole.cpp
  src/TestGrille.cpp src/Options.cpp)
target_include_directories(jdv_coeur PUBLIC include)

add_executable(jeu_de_la_vie main.cpp)
target_link_libraries(jeu_de_la_vie PRIVATE jdv_coeur)

# Le mode graphique est ajouté si SFML 2.x est installée.
# Sous Windows, on cherche aussi dans le dossier de l'utilisateur.
if(WIN32 AND EXISTS "$ENV{USERPROFILE}/SFML-2.6.2")
  file(TO_CMAKE_PATH "$ENV{USERPROFILE}/SFML-2.6.2" SFML_UTILISATEUR)
  list(APPEND CMAKE_PREFIX_PATH "${SFML_UTILISATEUR}")
endif()
find_package(SFML 2.5 COMPONENTS graphics window system QUIET)
if(SFML_FOUND)
  target_sources(jeu_de_la_vie PRIVATE src/ModeGraphique.cpp src/VueGrille.cpp)
  target_link_libraries(jeu_de_la_vie PRIVATE sfml-graphics sfml-window sfml-system)
  target_compile_definitions(jeu_de_la_vie PRIVATE JDV_AVEC_SFML)
  if(WIN32)
    # Copie les DLL de SFML à côté du programme pour qu'il puisse démarrer.
    foreach(module graphics window system)
      add_custom_command(TARGET jeu_de_la_vie POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
          $<TARGET_FILE:sfml-${module}> $<TARGET_FILE_DIR:jeu_de_la_vie>)
    endforeach()
  endif()
else()
  message(WARNING "SFML 2.x introuvable : seul le mode console sera compile.")
endif()

enable_testing()
add_executable(tests_jdv tests/tests.cpp)
target_link_libraries(tests_jdv PRIVATE jdv_coeur)
add_test(NAME tests_jdv COMMAND tests_jdv)
