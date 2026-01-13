#include "Hotel.h"

Hotel::Hotel() : identifiant_(""), nom_(""), ville_(""), valide_(false) {}

Hotel::Hotel(const std::string& identifiant, const std::string& nom, const std::string& ville)
    : identifiant_(identifiant), nom_(nom), ville_(ville), valide_(true) {
    if (identifiant_.empty()) valide_ = false;
    if (nom_.empty() || ville_.empty()) valide_ = false;
}

bool Hotel::estValide() const { return valide_; }
const std::string& Hotel::identifiant() const { return identifiant_; }
const std::string& Hotel::nom() const { return nom_; }
const std::string& Hotel::ville() const { return ville_; }
const std::vector<Chambre>& Hotel::chambres() const { return chambres_; }

bool Hotel::ajouterChambre(const Chambre& ch) {
    if (!valide_) return false;
    if (!ch.estValide()) return false;

    for (const auto& x : chambres_) {
        if (x.numero() == ch.numero()) {
            std::cout << "Erreur: chambre deja existante.\n";
            return false;
        }
    }
    chambres_.push_back(ch);
    return true;
}

bool Hotel::supprimerChambre(int numeroChambre) {
    for (size_t i = 0; i < chambres_.size(); ++i) {
        if (chambres_[i].numero() == numeroChambre) {
            chambres_.erase(chambres_.begin() + (long)i);
            return true;
        }
    }
    return false;
}

const Chambre* Hotel::trouverChambre(int numeroChambre) const {
    for (const auto& ch : chambres_) {
        if (ch.numero() == numeroChambre) return &ch;
    }
    return nullptr;
}

std::ostream& operator<<(std::ostream& os, const Hotel& h) {
    os << "Hotel [" << h.identifiant_ << "] " << h.nom_ << " - " << h.ville_ << "\n";
    os << "Chambres (" << h.chambres_.size() << "):\n";
    for (const auto& ch : h.chambres_) os << "  - " << ch << "\n";
    return os;
}
