#pragma once

namespace jdv {

class Regle;

// État d'une cellule. Les états ne portent aucune donnée : une seule instance
// de chaque est partagée par toutes les cellules (aucune allocation par cellule).
class EtatCellule {
public:
    virtual ~EtatCellule() = default;
    EtatCellule(const EtatCellule&) = delete;
    EtatCellule& operator=(const EtatCellule&) = delete;

    virtual bool estVivant() const = 0;
    // Chaque état sait quelle question poser à la règle (pas de "if vivant").
    virtual const EtatCellule& suivant(const Regle& regle, int voisinsVivants) const = 0;

protected:
    EtatCellule() = default;
};

class EtatVivant final : public EtatCellule {
public:
    static const EtatVivant& instance();
    bool estVivant() const override { return true; }
    const EtatCellule& suivant(const Regle& regle, int voisinsVivants) const override;

private:
    EtatVivant() = default;
};

class EtatMort final : public EtatCellule {
public:
    static const EtatMort& instance();
    bool estVivant() const override { return false; }
    const EtatCellule& suivant(const Regle& regle, int voisinsVivants) const override;

private:
    EtatMort() = default;
};

}
