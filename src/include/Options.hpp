#pragma once

#include <chrono>
#include <cstddef>
#include <filesystem>
#include <string>
#include <vector>

namespace jdv {

enum class Mode { Console, Graphique, Verification, Aide };

// Analyse de la ligne de commande.
struct Options {
    Mode mode = Mode::Console;
    std::filesystem::path fichierEntree;
    std::filesystem::path fichierAttendu;
    std::size_t iterations = 100;
    std::chrono::milliseconds delai{200};

    // Lève std::invalid_argument si les arguments sont incorrects.
    static Options analyser(const std::vector<std::string>& arguments);
    static std::string aide();
};

}
