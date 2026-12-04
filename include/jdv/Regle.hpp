#pragma once

namespace jdv {

// Règle d'évolution : hiérarchie indépendante de celle des états.
// Pour ajouter une variante, on dérive cette classe sans modifier le reste.
class Regle {
public:
    virtual ~Regle() = default;
    // Une cellule vivante reste-t-elle vivante ?
    virtual bool survit(int voisinsVivants) const = 0;
    // Une cellule morte devient-elle vivante ?
    virtual bool nait(int voisinsVivants) const = 0;
};

class RegleConway final : public Regle {
public:
    bool survit(int voisinsVivants) const override { return voisinsVivants == 2 || voisinsVivants == 3; }
    bool nait(int voisinsVivants) const override { return voisinsVivants == 3; }
};

}
