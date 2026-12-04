#pragma once

#include "jdv/Jeu.hpp"

namespace jdv {

// Façon de dérouler une partie. Le programme principal ne manipule que cette interface.
class ModeExecution {
public:
    virtual ~ModeExecution() = default;
    virtual void executer(Jeu& jeu) = 0;
};

}
